#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "skupno.h"

void zakleni(int semid)
{
    struct sembuf op;

    op.sem_num = 0;
    op.sem_op = -1;
    op.sem_flg = 0;

    semop(semid, &op, 1);
}

void odkleni(int semid)
{
    struct sembuf op;

    op.sem_num = 0;
    op.sem_op = 1;
    op.sem_flg = 0;

    semop(semid, &op, 1);
}

int main(){
    int shmid, semid, msqid, stevilka, zadnja;
    key_t kljuc_shm, kljuc_sem, kljuc_vrsta;
    struct skupni_pomnilnik *sp;
    struct mymsg sporocilo;
    char besedilo[256];

    kljuc_shm = ftok("/tmp", 'a');
    kljuc_sem = ftok("/tmp", 'b');
    kljuc_vrsta = ftok("/tmp", 'c');

    semid = semget(kljuc_sem, 1, 0664);
    shmid = shmget(kljuc_shm, 0, 0644);

    msqid = msgget(kljuc_vrsta, 0666 | IPC_CREAT);
    sp = shmat(shmid, NULL, 0);

    zadnja = 0;
    sporocilo.mtype = 1;

    while (1) {
        sleep(1);
        zakleni(semid);
        stevilka = sp->stevilka;
        strcpy(besedilo, sp->besedilo);
        odkleni(semid);

        if (stevilka == zadnja)
            continue;
        zadnja = stevilka;

        if (besedilo[0] == '\0')
            sporocilo.mtext[0] = '\0';
        else
            sprintf(sporocilo.mtext, "ID %d: %s\n", stevilka, besedilo);

        if (msgsnd(msqid, &sporocilo, strlen(sporocilo.mtext) + 1, 0) == -1) {
            perror("msgsnd");
            break;
        }
        printf("Posrednik: poslal sem sporocilo ID %d\n", stevilka);


        if (besedilo[0] == '\0')
            break;
    }

    shmdt(sp);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID, 0);
    return 0;
}
