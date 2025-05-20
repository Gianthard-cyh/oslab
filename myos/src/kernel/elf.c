#include "kernel/elf.h"
#include "common/string.h"
#include "kernel/vm.h"
#include "kernel/kalloc.h"
#include "kernel/printf.h"

void copy_and_map(pagetable_t pagetbl, uint64_t va, const void *src, long file_len, long mem_len, int perm) {
    while(file_len > 0) {
        void *page = kalloc();
        if (!page) {
            panic("Failed to allocate memory for page");
            return;
        }

        vmmap(pagetbl, va, (uint64_t)page, PGSIZE, perm);
        memcpy(page, src, file_len > PGSIZE ? PGSIZE : file_len);

        if (file_len > PGSIZE) {
            file_len -= PGSIZE;
            mem_len -= PGSIZE;
        } else {
            memset((char *)page + file_len, 0, PGSIZE - file_len);
            mem_len -= PGSIZE - file_len;
            file_len = 0;
        }

        src = (const uint8_t *)src + PGSIZE;
        va += PGSIZE;
    }

    while(mem_len > 0) {
        void *page = kalloc();
        if (!page) {
            panic("Failed to allocate memory for page");
            return;
        }

        vmmap(pagetbl, va, (uint64_t)page, PGSIZE, perm);
        memset(page, 0, PGSIZE);

        mem_len -= PGSIZE;
        va += PGSIZE;
    }
}

int load_elf(const void *elf_data,pagetable_t pagetbl) {
    const Elf64_Ehdr *header = (const Elf64_Ehdr *)elf_data;

    // Verify ELF magic number
    if (header->e_ident[0] != 0x7F || header->e_ident[1] != 'E' ||
        header->e_ident[2] != 'L' || header->e_ident[3] != 'F') {
        return -1; // Not a valid ELF file
    }

    // Check if it's a 64-bit ELF
    if (header->e_ident[4] != 2) { // EI_CLASS == 2 for 64-bit
        return -2; // Not a 64-bit ELF file
    }

    // Iterate over program headers
    const Elf64_Phdr *program_headers = (const Elf64_Phdr *)((const uint8_t *)elf_data + header->e_phoff);
    for (int i = 0; i < header->e_phnum; i++) {
        if (program_headers[i].p_type == 1) {
            int perm = PTE_U;
            int flags = program_headers[i].p_flags;

            if (flags & PH_PERM_X) perm |= PTE_X; // Execute
            if (flags & PH_PERM_W) perm |= PTE_W; // Write
            if (flags & PH_PERM_R) perm |= PTE_R; // Read

            copy_and_map(pagetbl, program_headers[i].p_vaddr,
                          (const uint8_t *)elf_data + program_headers[i].p_offset,
                          program_headers[i].p_filesz, program_headers[i].p_memsz, perm);
        }
    }

    return 0; // Success
}
