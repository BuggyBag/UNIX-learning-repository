#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printPID(char pidName){
    printf("\n\n PID %c", pidName);
    printf("\n Mi pid es: %d", getpid());
    printf("\n El pid de mi padre es: %d", getppid());
}

int main(void){
    pid_t pid_T, pid_v, pid_w, pid_s, pid_l, pid_p;

    pid_T = fork();

    //Child t process
    if(pid_T == 0){
        pid_v = fork();

        if (pid_v == 0){
            printPID('v');
            exit(1);
        }

        sleep(1);
        printPID('t');
        exit(1);
    }

    pid_w = fork();

    if(pid_w == 0){
        pid_s = fork();

        if (pid_s == 0){
            printPID('s');
            exit(1);
        }

        pid_l = fork();

        if (pid_l == 0){

            pid_p = fork();

            if (pid_p == 0){
                printPID('p');
                exit(1);
            }

            sleep(1);
            printPID('l');
            exit(1);
        }

        sleep(2);
        printPID('w');
        exit(1);
    }

    sleep(2);
    printPID('r');
    printf("\n\n");

    return 0;
}