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
//main function
int main(void){
  char command[100];
  printf("enter the command: ");
  if (!read_input(command,sizeof command)) {
    return 0;
  }
  char *args[20];
  printf("You entered: %s\n", command);
  tokinizing_command(command, args);
  for (int i = 0; args[i] != NULL; i++) {
    printf("%s\n",args[i]);
  }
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
