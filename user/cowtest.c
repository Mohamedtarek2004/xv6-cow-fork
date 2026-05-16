#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid;
  char *p;

  fprintf(2, "COW test started\n");

  p = sbrk(4096);
  if(p == (char*)-1){
    fprintf(2, "sbrk failed\n");
    exit(1);
  }

  p[0] = 'A';

  pid = fork();

  if(pid < 0){
    fprintf(2, "fork failed\n");
    exit(1);
  }

  if(pid == 0){
    fprintf(2, "child before write = %c\n", p[0]);
    p[0] = 'B';
    fprintf(2, "child after write = %c\n", p[0]);
    exit(0);
  } else {
    wait(0);
    fprintf(2, "parent after child write = %c\n", p[0]);

    if(p[0] == 'A')
      fprintf(2, "COW test passed\n");
    else
      fprintf(2, "COW test failed\n");
  }

  exit(0);
}

