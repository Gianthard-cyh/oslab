#include "kernel/elf.h"
#include "common/string.h"
#include "kernel/vm.h"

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
        if (program_headers[i].p_type == 1) { // PT_LOAD
            // TODO: Load segment into memory (this is a placeholder, actual memory management is needed)
            void *dest = (void *)program_headers[i].p_vaddr;
            const void *src = (const uint8_t *)elf_data + program_headers[i].p_offset;
            memcpy(dest, src, program_headers[i].p_filesz);

            // Zero out the remaining memory if p_memsz > p_filesz
            if (program_headers[i].p_memsz > program_headers[i].p_filesz) {
                memset((uint8_t *)dest + program_headers[i].p_filesz, 0,
                       program_headers[i].p_memsz - program_headers[i].p_filesz);
            }
        }
    }

    // Jump to the entry point (this is architecture-specific and requires additional setup)
    // Example: ((void (*)())header->e_entry)();

    return 0; // Success
}
