#include "kernel/ramfs.h"
#include "kernel/apps.h"
#include "common/string.h"
#include "kernel/printf.h"
#include "common/defs.h"

static ramfs_file_t ramfs_files[MAX_APPS];
static int ramfs_file_count = 0;

void ramfs_init(void) {
    ramfs_file_count = 0;
    for (int i = 0; i < app_meta_.num; i++) {
        if (i >= MAX_APPS) break;
        ramfs_files[i].name = app_meta_.apps[i].name;
        ramfs_files[i].start = app_meta_.apps[i].start;
        ramfs_files[i].size = (uint64_t)app_meta_.apps[i].end - (uint64_t)app_meta_.apps[i].start;
        ramfs_file_count++;
        printf("ramfs: init file %s, size %d\n", ramfs_files[i].name, ramfs_files[i].size);
    }
}

const ramfs_file_t *ramfs_open(const char *filename) {
    for (int i = 0; i < ramfs_file_count; i++) {
        if (strcmp(filename, ramfs_files[i].name) == 0) {
            return &ramfs_files[i];
        }
    }
    return NULL;
}

int ramfs_read(const ramfs_file_t *file, void *buf, uint64_t offset, uint64_t size) {
    if (offset >= file->size) return 0;
    if (offset + size > file->size) {
        size = file->size - offset;
    }
    memcpy(buf, (const char *)file->start + offset, size);
    return size;
}
