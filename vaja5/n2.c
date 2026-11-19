#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 33

void parse(char *niz_ukaz, char *args[]) {
    int i = 0;
    int j = 0;

    while (niz_ukaz[j] != '\0' && i < MAX_ARGS - 1) {

        while (niz_ukaz[j] == ' ') {
            j++;
        }

        if (niz_ukaz[j] == '\0') {
            break;
        }

        args[i] = &niz_ukaz[j];
        i++;

        while (niz_ukaz[j] != '\0' && niz_ukaz[j] != ' ') {
            j++;
        }

        if (niz_ukaz[j] == ' ') {
            niz_ukaz[j] = '\0';
            j++;
        }
    }

    args[i] = NULL;
}

void parse_strtok(char *niz_ukaz, char *args[]) {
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
    char *args[MAX_ARGS];
    int dolzina;
    int st_ukazov = 0;
    pid_t pid;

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

        st_ukazov++;
        if (st_ukazov % 2 == 0) {
            printf("[parse]\n");
            fflush(stdout);
            parse(ukaz, args);
        } else {
            printf("[strtok]\n");
            fflush(stdout);
            parse_strtok(ukaz, args);
        }

        if (args[0] == NULL) {
            continue;
        }

        pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror(args[0]);
            return 1;
        } else if (pid > 0) {
            wait(NULL);
        }
    }

    return 0;
}
