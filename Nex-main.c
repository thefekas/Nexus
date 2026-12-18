#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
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

int main(void)
{
  char prompt[100];
  printf("enter the prompt: ");
  if (!read_input(prompt,sizeof prompt)) {
    return 0;
  }
  printf("You entered: %s\n", prompt);
  pid_t pid = fork();
  if (pid<0) {
    printf("Error\n");
    return 1;
  }
  if (pid == 0) {
    char *args[] = {"ls","-l",NULL};
    if (execvp("ls", args) == -1) {
      printf("execvp Error\n");
    }
    printf("I am the child\n");
  }
  else {
    printf("I am the parent\n");
    waitpid(pid,NULL,0);
  }
}
