#include <stdint.h>
#include <stddef.h>
#include "user/syslib.h"
#define MAX_APPS 2

void _start() {
  // start all apps one by one
  const char *apps[] = {
      "02_hello_yield",
      "03_hello_timer",
      NULL
  };

  for (int i = 0; apps[i] != NULL; i++) {
    exec(apps[i], NULL);
    wait(-1);
  }

  exit(0);
}