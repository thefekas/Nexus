#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
//functions declaration
void remove_newline(char *str);
int read_input(char *buffer,size_t size);
void tokinizing_command(char *command, char **args);
void executing_comand(char **args);
//main function
int main(void){
  char command[100];
  char *args[20];
  while(1){
    printf("enter the command: ");
    if (!read_input(command,sizeof command)) {
      return 0;
    }
    tokinizing_command(command, args);
    if (args[0] == NULL) {
      continue;
    }
    if (strcmp(args[0],"exit")==0) {
      break;
    }
    executing_comand(args);
  }
  return 0;
}
//functions
void remove_newline(char *str){
  str[strcspn(str,"\n")] = '\0';
}
int read_input(char *buffer,size_t size){
  if (size == 0) {
    return 0;
  }
  if (fgets(buffer, size, stdin) != NULL){
    if (strchr(buffer,'\n') != NULL) {
      remove_newline(buffer);
      return 1;
    }
    else {
      int ch = getchar();
      if (ch != '\n' && ch != EOF) {
        while ((ch = getchar())!='\n' && ch != EOF) {
        }
        return 0;
      }
      else {
        return 1;
      }
    }
  }
  else {
    return 0;
  }
}
void tokinizing_command(char *command, char **args){
  char *token = strtok(command," ");
  int index = 0;
  while (token!=NULL){
    args[index] = token;
    token = strtok(NULL," ");
    index++;
  }
  args[index] = NULL;
}
void executing_comand(char **args){
  if (args[0]==NULL) {
    return;
  }
  pid_t pid = fork();
  if (pid < 0) {
    perror("fork");
    return;
  }
  if (pid == 0) {
    if (execvp(args[0],args) == -1){
      perror("execvp");
      _exit(EXIT_FAILURE);
    }
  }
  else {
    waitpid(pid, NULL, 0);
  }
}
