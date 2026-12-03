#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_prompt() {
  printf("$ ");
}

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  print_prompt();  

  char *cmd;
  size_t buff_len;
  while (getline(&cmd, &buff_len, stdin) != -1) {
    cmd[strlen(cmd)-1] = '\0';
    printf("%s: command not found\n", cmd);
    print_prompt();  
  }
  free(cmd);
  
  return 0;
}
