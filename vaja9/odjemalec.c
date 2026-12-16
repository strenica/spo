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
    struct sockaddr_in naslov;
    char vrstica[VRSTICA];
    char odgovor[VRSTICA];
    FILE *vhod;

    if (argc > 1) {
        vrata = atoi(argv[1]);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&naslov, 0, sizeof(naslov));
    naslov.sin_family = AF_INET;
    naslov.sin_port = htons(vrata);
    inet_pton(AF_INET, "127.0.0.1", &naslov.sin_addr);

    connect(sockfd, (struct sockaddr *)&naslov, sizeof(naslov));

    vhod = fdopen(sockfd, "r");

    while (fgets(vrstica, sizeof(vrstica), stdin) != NULL) {
        write(sockfd, vrstica, strlen(vrstica));

        fgets(odgovor, sizeof(odgovor), vhod);

        printf("%s", odgovor);
        fflush(stdout);
    }

    fclose(vhod);

    return 0;
}
