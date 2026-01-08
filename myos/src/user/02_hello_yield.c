#include <stdint.h>
#include "user/syslib.h"

char hello[] = "Hello, world! from proc _\n";

void _start() {
  int pid;
  pid = getpid();
  if(pid < 3){
    char app_name[] = "02_hello_yield";
    exec(app_name, 0);
  }
  for(int i = 0; i < 20; i++){
    for(int j = 0; j < 10000000; j++);
    hello[sizeof(hello) - 3] = '0' + (pid % 10);
    write(0, hello, sizeof(hello));
    yield();
  }
  exit(0);
}