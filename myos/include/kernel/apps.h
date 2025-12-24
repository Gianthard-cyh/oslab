#ifndef KERNEL_APPS_H
#define KERNEL_APPS_H

#include <stdint.h>

#define MAX_APPS 16

typedef struct {
  void *start;
  void *end;
  char *name;
} app_info_t;

typedef struct{
  uint64_t num;
  app_info_t apps[MAX_APPS];
  void *end;
} app_list_t;

extern app_list_t app_meta_;

#endif // KERNEL_APPS_H