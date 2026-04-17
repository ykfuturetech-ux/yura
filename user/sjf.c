#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid1, pid2, pid3;
  
  // Fork child 1 (long burst)
  pid1 = fork();
  if (pid1 == 0) {
    // Child 1 process
    printf("Child 1 started (pid = %d)\n", getpid());
    
    // Long CPU burst (simulate with loop)
    for (int i = 0; i < 1000000000; i++) {
      asm("nop");
    }
    
    printf("Child 1 finished\n");
    exit(0);
  }
  
  // Fork child 2 (medium burst)
  pid2 = fork();
  if (pid2 == 0) {
    // Child 2 process
    printf("Child 2 started (pid = %d)\n", getpid());
    
    // Medium CPU burst
    for (int i = 0; i < 500000000; i++) {
      asm("nop");
    }
    
    printf("Child 2 finished\n");
    exit(0);
  }
  
  // Fork child 3 (short burst)
  pid3 = fork();
  if (pid3 == 0) {
    // Child 3 process
    printf("Child 3 started (pid = %d)\n", getpid());
    
    // Short CPU burst
    for (int i = 0; i < 100000000; i++) {
      asm("nop");
    }
    
    printf("Child 3 finished\n");
    exit(0);
  }
  
  // Parent waits for all children
  wait(0);
  wait(0);
  wait(0);
  
  printf("Parent done.\n");
  exit(0);
}