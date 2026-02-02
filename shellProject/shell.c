#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS 100

int main() {

    char input[MAX_INPUT];
    char* args[MAX_ARGS]; // Array to hold command arguments
    
    while(1){
        printf("tsh>");
        fflush(stdout); // Ensure prompt is displayed immediately 

        if(fgets(input, MAX_INPUT, stdin) == NULL) {
            perror("fgets error");
            continue; 
        }

        input[strcspn(input, "\n")] = 0; // Remove newline character

        if(strcmp(input, "exit") == 0) {
            break; // Exit the loop if user types 'exit'
        }

        char* token = strtok(input, " ");
        int i = 0;
        while(token != NULL && i < MAX_ARGS - 1) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL; // Null-terminate the argument list

        if(strcmp(args[0], "cd") == 0) {
            if(args[1] == NULL) {
                fprintf(stderr, "cd: expected argument\n");
            } else {
                if(chdir(args[1]) != 0) {
                    perror("cd error");
                }
            }
            continue; // Skip the rest of the loop for 'cd' command
        }

        __pid_t pid = fork(); // Create a new process

         if(pid == 0) {
            // Child process
            if(execvp(args[0], args) < 0) {
                perror("execvp error");
                exit(EXIT_FAILURE);
            }
            exit(EXIT_SUCCESS);

        }else if(pid < 0) {
            // Parent process
            int status;
            waitpid(pid, &status, 0); // Wait for child process to finish
            printf("Child process finished with status %d\n", status);
        }else {
            perror("fork error");
        }
            
    }
    
    return 0;
}
