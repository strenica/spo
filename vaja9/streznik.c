#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define VRSTICA 256

int main(int argc, char *argv[])
{
    int vrata = 9876;
    int sockfd;
    int odjemalec;
    struct sockaddr_in naslov;
    struct sockaddr_in odjemalcev_naslov;
    socklen_t dolzina;
    char ip[INET_ADDRSTRLEN];
    char vrstica[VRSTICA];
    char odgovor[VRSTICA];
    double a;
    double b;
    char op;
    FILE *vhod;

    if (argc > 1) {
        vrata = atoi(argv[1]);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&naslov, 0, sizeof(naslov));
    naslov.sin_family = AF_INET;
    naslov.sin_port = htons(vrata);
    naslov.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&naslov, sizeof(naslov));
    listen(sockfd, SOMAXCONN);

    printf("Streznik poslusa na vratih %d ...\n", vrata);
    fflush(stdout);

    while (1) {
        dolzina = sizeof(odjemalcev_naslov);
        odjemalec = accept(sockfd, (struct sockaddr *)&odjemalcev_naslov, &dolzina);

        inet_ntop(AF_INET, &odjemalcev_naslov.sin_addr, ip, sizeof(ip));
        printf("Povezan odjemalec: %s:%d\n", ip, ntohs(odjemalcev_naslov.sin_port));
        fflush(stdout);

        vhod = fdopen(odjemalec, "r");

        while (fgets(vrstica, sizeof(vrstica), vhod) != NULL) {

            if (sscanf(vrstica, "%lf %c %lf", &a, &op, &b) != 3) {
                strcpy(odgovor, "NAPAKA\n");
            } else if (op == '+') {
                sprintf(odgovor, "%g\n", a + b);
            } else if (op == '-') {
                sprintf(odgovor, "%g\n", a - b);
            } else if (op == '*') {
                sprintf(odgovor, "%g\n", a * b);
            } else if (op == '/' && b != 0) {
                sprintf(odgovor, "%g\n", a / b);
            } else {
                strcpy(odgovor, "NAPAKA\n");
            }

            write(odjemalec, odgovor, strlen(odgovor));
        }

        fclose(vhod);
        printf("Odjemalec je zakljucil povezavo.\n");
        fflush(stdout);
    }

    return 0;
}
