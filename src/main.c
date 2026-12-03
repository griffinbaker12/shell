#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXIT "exit"

void print_prompt() {
  printf("$ ");
}

int is_exit(char *cmd) { return strcmp(EXIT, cmd); }

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  print_prompt();  

  char *cmd;
  size_t buff_len;
  while (getline(&cmd, &buff_len, stdin) != -1) {
    cmd[strlen(cmd)-1] = '\0';
    if (is_exit(cmd) == 0) { exit(0); };
    printf("%s: command not found\n", cmd);
    print_prompt();  
  }
  free(cmd);
  
  return 0;
}
