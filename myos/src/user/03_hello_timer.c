#include <stdint.h>
#include "user/syslib.h"

char hello[] = "Hello, world! from proc _\n";

void _start() {
  int pid;
  pid = getpid();
  if(pid < 5){
    char app_name[] = "03_hello_timer";
    exec(app_name, 0);
  }
  for(int i = 0; i < 200; i++){
    for(int j = 0; j < 1000; j++);
    hello[sizeof(hello) - 3] = '0' + (pid % 10);
    write(0, hello, sizeof(hello));
  }
  exit(0);
}