#include <stdio.h>
#include "skupno.h"

int main(int argc, char *argv[]){
    FILE *datoteka;
    int msqid;
    struct mymsg sporocilo;

    if (argc != 2) {
        printf("Uporaba: %s ime_datoteke\n", argv[0]);
        return 1;
    }

    datoteka = fopen(argv[1], "w");
    if (datoteka == NULL) { perror("fopen"); return 1; }

    msqid = msgget(ftok("/tmp", 'c'), 0666 | IPC_CREAT);

    while (1) {
        if (msgrcv(msqid, &sporocilo, sizeof(sporocilo.mtext), 0, 0) == -1) {
            perror("msgrcv");
            break;
        }

        if (sporocilo.mtext[0] == '\0')
            break;

        fputs(sporocilo.mtext, datoteka);
        printf("Zapisovalec: zapisal sem: %s", sporocilo.mtext);
    }

    fclose(datoteka);
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}
