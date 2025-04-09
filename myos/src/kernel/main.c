#include <kernel/printf.h>
#include <kernel/sbi.h>

extern char hello_str[];

int main() {
  printf("%s", hello_str);
  panic("core panic");
  while (1)
    ;
}
