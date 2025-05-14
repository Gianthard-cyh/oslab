add_rules("mode.debug", "mode.release")
set_policy("check.auto_ignore_flags", false)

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

for _, filepath in ipairs(os.files("user/*.c")) do
    local filename = path.basename(filepath)

    target(filename)
				base()
				add_includedirs("myos/include")
        add_files(filepath)
				set_ldflags("-T myos/src/user/linker.ld", { force = true })
        set_filename(filename .. ".o")
        set_targetdir("build")
end

target("kernel")
		base()
		add_includedirs("myos/include") -- 添加包含路径
		add_ldflags("-T myos/src/kernel/linker.ld", { force = true }) -- 指定链接脚本
		set_targetdir("myos/build/kernel") -- 设置输出目录

		add_files("myos/src/kernel/**.c", "myos/src/kernel/**.S", "myos/src/common/**.c") -- 添加源码

target("fw_dynamic.bin")
		set_kind("phony") -- 伪目标
		set_default(false) -- 默认不构建

		on_build(function(target)
			os.exec("cd opensbi && make PLATFORM=generic CROSS_COMPILE=riscv64-unknown-elf-")
		end)

		on_clean(function(target)
			os.exec("make -C opensbi clean")
			os.exec("xmake clean -P myos")
		end)

target("run")
		set_kind("phony")
		set_default(false)
		add_deps("fw_dynamic.bin")
		on_run(function()
			if is_mode("debug") then
				-- 启动 QEMU 以进行调试
				os.exec(
					"qemu-system-riscv64 -machine virt -bios opensbi/build/platform/generic/firmware/fw_dynamic.bin -kernel myos/build/myos -serial mon:stdio -nographic -s -S"
				)
				print("QEMU has been started in debug mode. Connect GDB to localhost:1234.")

				-- 启动 GDB 调试器并连接到 QEMU
				os.exec("riscv64-linux-gnu-gdb myos/build/myos -ex 'target remote localhost:1234'")
			else
				os.exec(
					"qemu-system-riscv64 -machine virt -bios opensbi/build/platform/generic/firmware/fw_dynamic.bin -kernel myos/build/myos -serial mon:stdio -nographic"
				)
			end
		end)
