#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979
#define P 1'000'000
#define Ps_MAX 1'000'000'000
#define MEJNIK 100'000'000

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t pogoj = PTHREAD_COND_INITIALIZER;

long long Zs = 0;
long long Ps = 0;
long long mejnik = MEJNIK;

void *nit(void *podatek)
{
    int i;
    int z;
    int konec;
    double x;
    double y;
    unsigned int seme;
    struct timespec cas;

    clock_gettime(CLOCK_REALTIME, &cas);
    seme = cas.tv_nsec ^ pthread_self();

    while (1) {
        z = 0;

        for (i = 0; i < P; i++) {
            x = ((double)rand_r(&seme) / RAND_MAX) * PI;
            y = ((double)rand_r(&seme) / RAND_MAX);

            if (y < sin(x)) {
                z = z + 1;
            }
        }

        pthread_mutex_lock(&mutex);

        Zs = Zs + z;
        Ps = Ps + P;

        printf("nit %lu: blok %d poskusov, %d zadetkov -> Ps=%lld\n", (unsigned long)pthread_self(), P, z, Ps);

        if (Ps >= Ps_MAX) {
            konec = 1;
        } else {
            konec = 0;
        }

        pthread_cond_signal(&pogoj);

        pthread_mutex_unlock(&mutex);

        if (konec == 1) {
            break;
        }
    }

    return NULL;
}

int main(int argc, char **argv){
    pthread_t *niti;
    int n;
    int i;
    long long poskusov;
    double priblizek;
    double cas;
    struct timespec zacetek;
    struct timespec konec;

    if (argc != 2) {
        return 1;
    }

    n = atoi(argv[1]);

    if (n < 1) {
        return 1;
    }

    niti = malloc(n * sizeof(pthread_t));
    if (niti == NULL) {
        return 1;
    }

    clock_gettime(CLOCK_MONOTONIC, &zacetek);

    for (i = 0; i < n; i++) {
        pthread_create(&niti[i], NULL, nit, NULL);
    }

    printf("    poskusi     priblizek      napaka\n");

    pthread_mutex_lock(&mutex);

    while (Ps < Ps_MAX || Ps >= mejnik) {
        if (Ps >= mejnik) {
            priblizek = PI * Zs / Ps;
            printf("%11lld %13.6f %11.6f\n", Ps, priblizek, priblizek - 2.0);
            fflush(stdout);

            while (mejnik <= Ps) {
                mejnik = mejnik + MEJNIK;
            }
        } else {
            pthread_cond_wait(&pogoj, &mutex);
        }
    }

    pthread_mutex_unlock(&mutex);

    for (i = 0; i < n; i++) {
        pthread_join(niti[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &konec);

    cas = (konec.tv_sec - zacetek.tv_sec) + (konec.tv_nsec - zacetek.tv_nsec) * 1e-9;

    poskusov = Ps;
    priblizek = PI * Zs / Ps;

    printf("\nStevilo niti: %d\n", n);
    printf("Stevilo poskusov: %lld\n", poskusov);
    printf("Priblizek integrala: %.6f\n", priblizek);
    printf("Tocna vrednost: 2.000000\n");
    printf("Napaka: %.6f\n", priblizek - 2.0);
    printf("Preteceni cas: %.3f s\n", cas);

    free(niti);

    return 0;
}
