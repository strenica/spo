#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int cas = 0;
int nadaljuj = 1;

void sigint_handler(int sig) {
    printf("Prejel sem signal %d.\n", sig);
}

void alarm_handler(int sig) {
    cas = cas + 5;
    printf("Alarm v casu t = %d ...\n", cas);

    if (cas == 5) {
        signal(SIGINT, SIG_IGN);
        printf("Ignoriram signal SIGINT ...\n");
    } else if (cas == 10) {
        signal(SIGINT, SIG_DFL);
        printf("Privzeta akcija za SIGINT ...\n");
    } else if (cas == 15) {
        nadaljuj = 0;
    }

    if (nadaljuj) {
        alarm(5);
    }
}

int main() {
    printf("Lovim signal SIGINT ...\n");

    signal(SIGINT, sigint_handler);
    signal(SIGALRM, alarm_handler);
    alarm(5);

    while (nadaljuj) {
        pause();
    }

    return 0;
}
