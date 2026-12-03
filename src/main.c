#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  printf("$ ");
  
  char *cmd;
  size_t buff_len;
  while (getline(&cmd, &buff_len, stdin) != -1) {
    cmd[strlen(cmd)-1] = '\0';
    printf("%s: command not found\n", cmd);
  }
  
  return 0;
}
