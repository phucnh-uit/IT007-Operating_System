#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/wait.h>
#define MAXLINE 80 /* The maximum length command */

// gcc bash.c -o bash -lreadline

int main(void) {
    char *args[MAXLINE/2 + 1]; /* command line arguments */
    int run = 1; /* flag to determine when to exit
    program */

    char *input;
    while (run) {
        *input = readline("nhp_sh> "); 

        if (input == NULL || strcmp(input, "exit") == 0) {
            free(input);
            break;
        }

        if (strlen(input) > 0) {
            add_history(input); // thêm vào history
        }

        // Tách thành các token
        int i = 0;
        char *token = strtok(input, " ");
        while (token != NULL && i < MAX_LINE / 2) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL;

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            execvp(args[0], args);
            perror("Command failed");
            exit(1);
        } 
        else wait(NULL);

        free(input); // giải phóng bộ nhớ do readline cấp
    }

    return 0;
}