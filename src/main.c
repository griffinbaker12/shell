#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXIT "exit"
#define ECHO "echo"

void print_prompt() {
  printf("$ ");
}

int is_exit(char *cmd) { return strcmp(EXIT, cmd); }
char *is_echo(char *cmd) {
  int cmd_check_len = 24;
  char cmd_to_check[cmd_check_len];
    
  int i = 0;
  char c;
  while ((c=cmd[i]) != ' ') { 
    assert(cmd_check_len >= i);
    cmd_to_check[i++] = c;
  }
  i++;
  if (strcmp(cmd_to_check, ECHO) == 0) { return cmd + i; } 
  return "";
};

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  print_prompt();  

  char *cmd;
  char *val;
  size_t buff_len;
  while (getline(&cmd, &buff_len, stdin) != -1) {
    cmd[strlen(cmd)-1] = '\0';
    if (is_exit(cmd) == 0) { exit(0); }
    if (strcmp((val=is_echo(cmd)), "") != 0) {
      printf("%s\n", val);
    } else {
      printf("%s: command not found\n", cmd);
    }
    print_prompt();  
  }
  free(cmd);
  
  return 0;
}
