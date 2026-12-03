#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ECHO "echo"
#define EXIT "exit"
#define TYPE "type"

void print_prompt() {
  printf("$ ");
}

char *parse_cmd(char *cmd, char *cmd_to_check) {
  // TODO: this can just be the len check, doesn't need allocation
  
  // TODO: should be dynamic
  size_t cmd_buff_len = 48;
  char cmd_buff[cmd_buff_len];
    
  size_t i = 0;
  while (cmd[i] != ' ' && cmd[i] != '\0') { 
    assert(i < cmd_buff_len - 1);
    cmd_buff[i] = cmd[i];
    i++;
  }
  cmd_buff[i] = '\0';
  if (strcmp(cmd_buff, cmd_to_check) == 0) {
    return (cmd[i] == ' ' ? (cmd + i + 1) : cmd + i);
  } 
  return NULL;
}

int is_exit(char *cmd) {
  return strcmp(EXIT, cmd);
}
char *is_echo(char *cmd) {
  char *boundary_loc = parse_cmd(cmd, ECHO);
  // e.g., can handle in here if we're at EOL to print newline
  return boundary_loc;
};
int is_builtin(const char *cmd) {
  if (!cmd) return -1;
  static const char *const builtins[] = {"cd", "echo", "exit", "pwd", "type"};
  static const size_t builtin_ct = sizeof(builtins) / sizeof(builtins[0]);
  for (size_t i = 0; i < builtin_ct; i++) {
    if (strcmp(builtins[i], cmd) == 0) {
      return 0;
    }
  }
  return -1;
};
char *get_type(char *cmd) {
  return "not implemented, wanted to just use val from outer scope";
}
void handle_type(char *v) {
  if (is_builtin(v) == 0) {
      printf("%s is a shell builtin\n", v);
  } else {
    printf("%s: not found\n", v);
  }
}

int main(int argc, char *argv[]) {
  // flush after every printf
  setbuf(stdout, NULL);

  print_prompt();  

  char *cmd = NULL, *val = NULL;
  size_t buff_len = 0;
  while (getline(&cmd, &buff_len, stdin) != -1) {
    cmd[strlen(cmd)-1] = '\0';
    if (is_exit(cmd) == 0) { exit(0); }
    if ((val=is_echo(cmd)) != NULL) {
      printf("%s\n", val);
    } else if ((val = parse_cmd(cmd, TYPE)) != NULL) {
      handle_type(val);
    } else {
      printf("%s: command not found\n", cmd);
    }
    print_prompt();  
  }
  free(cmd);
  
  return 0;
}
