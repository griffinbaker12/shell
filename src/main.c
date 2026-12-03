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
  // TODO: should be dynamic
  size_t cmd_check_len = 48;
  char cmd_to_check[cmd_check_len];
    
  size_t i = 0;
  while (cmd[i] != ' ' && cmd[i] != '\0') { 
    assert(i < cmd_check_len - 1);
    cmd_to_check[i] = cmd[i];
    i++;
  }
  cmd_to_check[i] = '\0';

  if (strcmp(cmd_to_check, ECHO) == 0) { return (cmd[i] == ' ' ? (cmd + i + 1) : cmd + i); } 
  return "";
};

int main(int argc, char *argv[]) {
  // flush after every printf
  setbuf(stdout, NULL);

  print_prompt();  

  char *cmd, *val;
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
