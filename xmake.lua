add_rules("mode.debug", "mode.release")
set_policy("check.auto_ignore_flags", false)

option("debugprint")
    set_default(false)
    set_description("Enable debug print")
		set_showmenu(true)
		add_defines("DEBUG_PRINT")
option_end()

set_kind("standalone")
toolchain("riscv64-unknown-elf")
		set_toolset("cc", "riscv64-unknown-elf-gcc")
		set_toolset("cxx", "riscv64-unknown-elf-g++")
		set_toolset("as", "riscv64-unknown-elf-gcc")
		set_toolset("strip", "riscv64-unknown-elf-strip")
		set_toolset("ld", "riscv64-unknown-elf-ld")
		set_toolset("ar", "riscv64-unknown-elf-ar")

function base()
		set_kind("binary") -- kernel 生成 ELF 可执行文件
		set_arch("riscv64") -- 目标架构 RISC-V 64
		set_toolchains("riscv64-unknown-elf") -- 使用 RISC-V 工具链
		add_cflags("-mcmodel=medany", { force = true })
		add_cflags("-fno-pie", { force = true })
		add_cflags("-nostdlib", { force = true })
		add_cflags("-fno-common", "-nostdlib")
		add_cflags("-fno-builtin-strncpy", "-fno-builtin-strncmp", "-fno-builtin-strlen")
		add_cflags("-fno-builtin-memset", "-fno-builtin-memmove", "-fno-builtin-memcmp")
		add_cflags("-fno-builtin-log", "-fno-builtin-bzero", "-fno-builtin-strchr")
		add_cflags("-fno-builtin-exit", "-fno-builtin-malloc", "-fno-builtin-putc")
		add_cflags("-fno-builtin-free", "-fno-builtin-memcpy")
		add_cflags("-fno-builtin-printf", "-fno-builtin-fprintf", "-fno-builtin-vprintf")
		add_ldflags("-nostdlib", { force = true })
end

local app_targets = {}
for _, filepath in ipairs(os.files("myos/src/user/**.c")) do
    local filename = path.basename(filepath)
    if filename ~= "syslib" then
        table.insert(app_targets, filename)

        target(filename)
            base()
            add_includedirs("myos/include")
            add_files(filepath)
            add_files("myos/src/user/syslib.c")
            add_ldflags("-T myos/src/user/linker.ld", { force = true })
            set_filename(filename .. ".o")
            set_targetdir("myos/build/user")
    end
end

target("applist.S")
    set_kind("phony")
		add_deps(app_targets)
    on_build(function (target)
        local app_dir = path.join(os.projectdir(), "myos/build/user/")
        local output_file = path.join(os.projectdir(), "myos/build/applist.S")

        local bins = os.files(path.join(app_dir, "*.o"))
        table.sort(bins)

        local asm = {}
        table.insert(asm, ".section .data")
        table.insert(asm, ".align 3")
        table.insert(asm, ".global app_meta_")
        table.insert(asm, "app_meta_:")
        table.insert(asm, string.format("    .quad %d", #bins))
        for i = 1, #bins do
            table.insert(asm, string.format("    .quad app_%d_start", i - 1))
            table.insert(asm, string.format("    .quad app_%d_end", i - 1))
            table.insert(asm, string.format("    .quad app_%d_name", i - 1))
        end

        for i, bin in ipairs(bins) do
            local base = string.format("app_%d", i - 1)
            local rel_path = path.relative(bin, os.projectdir())
            local name = path.basename(bin)
            -- Remove .o extension if present (though basename usually keeps it if it's not the last part, but here bin is .o file)
            -- The bin is "filename.o". path.basename("path/to/filename.o") -> "filename.o"
            -- We probably want just "filename".
            name = name:gsub("%.o$", "")

            table.insert(asm, "")
            table.insert(asm, ".section .data")
            table.insert(asm, string.format(".global %s_start", base))
            table.insert(asm, string.format(".global %s_end", base))
            table.insert(asm, string.format(".global %s_name", base))
            table.insert(asm, string.format("%s_start:", base))
            table.insert(asm, string.format('    .incbin "%s"', rel_path))
            table.insert(asm, string.format("%s_end:", base))
            table.insert(asm, string.format("%s_name:", base))
            table.insert(asm, string.format('    .string "%s"', name))
        end

        io.writefile(output_file, table.concat(asm, "\n"))
        cprint("${green}✔ 生成 applist.S 成功，共有 %d 个 apps", #bins)
    end)


target("kernel")
		base()
		add_deps("applist.S") -- 依赖 applist.S
		add_deps("fw_dynamic.bin")
		add_includedirs("myos/include") -- 添加包含路径
		add_ldflags("-T myos/src/kernel/linker.ld", { force = true }) -- 指定链接脚本
		set_targetdir("myos/build/kernel") -- 设置输出目录

		add_files("myos/src/kernel/**.c", "myos/src/kernel/**.S", "myos/src/common/**.c", "myos/build/applist.S") -- 添加源码

target("fw_dynamic.bin")
		set_kind("phony") -- 伪目标
		set_default(false) -- 默认不构建

		on_build(function(target)
			os.exec("/usr/bin/make -C opensbi PLATFORM=generic CROSS_COMPILE=riscv64-linux-gnu- -j$(nproc)")
		end)

		on_clean(function(target)
			os.exec("/usr/bin/make -C opensbi clean")
		end)

target("run")
		set_kind("phony")
		set_default(false)
		on_run(function()
			if is_mode("debug") then
				-- 启动 QEMU 以进行调试
				os.exec(
					"qemu-system-riscv64 -machine virt -bios opensbi/build/platform/generic/firmware/fw_dynamic.bin -kernel myos/build/kernel/kernel -serial mon:stdio -nographic -s -S"
				)
				print("QEMU has been started in debug mode. Connect GDB to localhost:1234.")

				-- 启动 GDB 调试器并连接到 QEMU
				os.exec("riscv64-linux-gnu-gdb myos/build/myos -ex 'target remote localhost:1234'")
			else
				os.exec(
					"qemu-system-riscv64 -machine virt -bios opensbi/build/platform/generic/firmware/fw_dynamic.bin -kernel myos/build/kernel/kernel -serial mon:stdio -nographic"
				)
			end
		end)
