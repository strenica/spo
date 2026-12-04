#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 33

void parse(char *niz_ukaz, char *args[]) {
    int i = 0;
    char *token = strtok(niz_ukaz, " ");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i] = token;
        i++;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
}

int main() {
    char ukaz[128];
    char *args1[MAX_ARGS];
    char *args2[MAX_ARGS];
    char *locilo;
    char *desna;
    int dolzina;
    int fd[2];
    pid_t pid;
    pid_t pid1;
    pid_t pid2;

    while (1) {
        printf("n2: ");
        fflush(stdout);

        if (fgets(ukaz, sizeof(ukaz), stdin) == NULL) {
            break;
        }

        dolzina = strlen(ukaz);
        if (dolzina > 0 && ukaz[dolzina - 1] == '\n') {
            ukaz[dolzina - 1] = '\0';
        }

        if (ukaz[0] == '\0') {
            continue;
        }
        locilo = strstr(ukaz, "=>");
        if (locilo != NULL) {
            *locilo = '\0';
            desna = locilo + 2;
        } else {
            desna = NULL;
        }
        parse(ukaz, args1);
        if (desna != NULL) {
            parse(desna, args2);
        }
        if (args1[0] == NULL) {
            continue;
        }

        if (desna == NULL || args2[0] == NULL) {
            pid = fork();
            if (pid == 0) {
                execvp(args1[0], args1);
                perror(args1[0]);
                return 1;
            } else if (pid > 0) {
                wait(NULL);
            }
        } else {
            pipe(fd);

            pid1 = fork();
            if (pid1 == 0) {
                dup2(fd[1], 1);
                close(fd[0]);
                close(fd[1]);
                execvp(args1[0], args1);
                perror(args1[0]);
                return 1;
            }

            pid2 = fork();
            if (pid2 == 0) {
                dup2(fd[0], 0);
                close(fd[0]);
                close(fd[1]);
                execvp(args2[0], args2);
                perror(args2[0]);
                return 1;
            }

            close(fd[0]);
            close(fd[1]);

            wait(NULL);
            wait(NULL);
        }
    }

    return 0;
}
