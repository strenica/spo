#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "skupno.h"

#define ST_SPOROCIL 5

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

    if (semop(semid, &op, 1) == -1) { perror("semop"); exit(1); }
}

int main(){
    int shmid, semid, i;
    key_t kljuc_shm, kljuc_sem;
    struct skupni_pomnilnik *sp;
    union semun arg;

    kljuc_shm = ftok("/tmp", 'a');
    printf("kljuc a: %i: ",kljuc_shm);
    kljuc_sem = ftok("/tmp", 'b');
    printf("kljuc b: %i: \n",kljuc_sem);

    shmid = shmget(kljuc_shm, sizeof(struct skupni_pomnilnik), 0644 | IPC_CREAT);
    printf("shmid: %i ",shmid);
    semid = semget(kljuc_sem, 1, 0664 | IPC_CREAT);
    printf("semid: %i \n",semid);

    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);

    sp = shmat(shmid, NULL, 0);
    sp->stevilka = 0;

    for (i = 1; i <= ST_SPOROCIL; i++) {
        zakleni(semid);
        sp->stevilka = i;
        if (i < ST_SPOROCIL)
            strcpy(sp->besedilo, "To je sporocilo.");
        else
            sp->besedilo[0] = '\0';

        printf("Generator: zapisal sem sporocilo ID %d\n", i);
        sleep(2);
        odkleni(semid);
        sleep(2);
    }

    shmdt(sp);
    return 0;
}
