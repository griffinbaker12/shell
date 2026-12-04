#include <assert.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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
  return "not implemented, wanted to just using val from outer scope";
}
/* /opt/homebrew/opt/go/bin:/Users/griffinbaker/go/bin:/opt/homebrew/opt/go/bin:/Users/griffinbaker/go/bin:/Users/griffinbaker/.local/bin:/Users/griffinbaker/.pyenv/shims:/opt/homebrew/bin:/opt/homebrew/sbin:/usr/local/bin:/System/Cryptexes/App/usr/bin:/usr/bin:/bin:/usr/sbin:/sbin:/var/run/com.apple.security.cryptexd/codex.system/bootstrap/usr/local/bin:/var/run/com.apple.security.cryptexd/codex.system/bootstrap/usr/bin:/var/run/com.apple.security.cryptexd/codex.system/bootstrap/usr/appleinternal/bin:/pkg/env/global/bin:/usr/local/go/bin:/Users/griffinbaker/.opencode/bin:/Users/griffinbaker/.local/bin:/opt/homebrew/bin:/opt/homebrew/sbin:/Users/griffinbaker/.cargo/bin:/Applications/kitty.app/Contents/MacOS:/Users/griffinbaker/.local/share/nvim/mason/bin */
void search_path(char *cmd) {
  char *path_vals = getenv("PATH");
  if (path_vals == NULL) return;
  size_t i = 0;
  // TODO: should be dynamic
  char cp[500];
  DIR *dir;
  struct dirent *ent;
  char found = 0;
  while (path_vals[i] != '\0') {
    size_t cpp = 0;
    while (path_vals[i] != ':' && path_vals[i] != '\0') {
      cp[cpp] = path_vals[i]; 
      i++;
      cpp++;
    }
    // end current path where ':' used to be
    cp[cpp] = '\0';
    /* printf("searching path: %s\n", cp); */
    if ((dir = opendir(cp)) == NULL) {
        perror("opendir() error");
    } else {
      // DIR is a pointer to the directory stream
      // readdir return pointer to dirent structure at next pos
      while ((ent = readdir(dir)) != NULL) {
         /* printf("    -> %s", ent->d_name);  */
         if (access(ent->d_name, X_OK)) {
            if (strcmp(ent->d_name, cmd) == 0) {
              strcat(cp, "/");
              strcat(cp, ent->d_name);
              printf("%s is %s\n", cmd, cp);
              found = 1;
              break;
            }
         }
         /* printf("\n"); */
      }
    }
    if (found) break;
    if (path_vals[i] == ':') {
      i++;
    }
    printf("%s: not found\n", cmd);
  }
  closedir(dir);
}
void handle_type(char *v) {
  if (is_builtin(v) == 0) {
      printf("%s is a shell builtin\n", v);
  } else {
    search_path(v);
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
