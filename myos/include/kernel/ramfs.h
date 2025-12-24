#ifndef KERNEL_RAMFS_H
#define KERNEL_RAMFS_H

#include <stdint.h>

typedef struct {
    const char *name;
    const void *start;
    uint64_t size;
} ramfs_file_t;

void ramfs_init(void);
const ramfs_file_t *ramfs_open(const char *filename);
int ramfs_read(const ramfs_file_t *file, void *buf, uint64_t offset, uint64_t size);

#endif // KERNEL_RAMFS_H
