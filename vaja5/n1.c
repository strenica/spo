#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    char ukaz[64];
    int dolzina;
    pid_t pid;

    while (1) {
        printf("> ");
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

        pid = fork();

        if (pid == 0) {
            execlp(ukaz, ukaz, NULL);
            perror(ukaz);
            return 1;
        } else if (pid > 0) {
            wait(NULL);
        } else {
            perror("fork");
        }
    }

    return 0;
}
