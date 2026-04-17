#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <sys/wait.h>
#include<sys/types.h>
#include<unistd.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

int main() {

    char input[MAX_INPUT];

    // Array of strings
    char* args[MAX_ARGS];

    while(1) {
        printf("shell > ");
        fflush(stdout);

        if(fgets(input,MAX_INPUT, stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        input[strcspn(input,"\n")] = '\0';

        if(strcmp(input,"exit") == 0) {
            printf("------program terminated------\n");
            break;
        }     // string compare



        char* token = strtok(input," ");
        int i=0;
        while(token!=NULL && i<MAX_ARGS-1) {
            args[i++] = token;
            token = strtok(NULL," ");
        }

        args[i] = NULL;


        // args[0] is the command so if cd then cd .... will be in args[0] only
        if(strcmp(args[0],"cd")==0) {
            if(args[1]==NULL) {
                perror("cd: Missing Arguments");
            } else if(chdir(args[1]) != 0) {        // if equal to 0 then successful
                perror("cd failed");
            }
            continue;
        }


        pid_t pid = fork();

        if(pid==0) {
            // Child Program
            execvp(args[0], args);
            // If code reaches below execvp then there's some error
            perror("execvp failed!!");
            exit(EXIT_FAILURE);
        }
        else if(pid>0) {
            // Parent Program
            int status;
            waitpid(pid,&status, 0); 
            printf("Exit Status: %d\n",status);
        }
        else {
            perror("Fork Failed!!");
        }
    }

    return 0;
}