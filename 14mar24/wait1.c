#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

int main(){
    pid_t pid_L, pid_D;
    int status;

    pid_L = fork();
    if (pid_L < 0){
        perror("pid_l");
    }

    //Child L process
    if(pid_L == 0){
        sleep(3);
        printf("Terminé mi ejecución; pid %d.\n", getpid());
        printf("Pid de mi padre %d. \n\n", getppid());
        exit(1);
    }

    pid_D = fork();
    if (pid_D < 0){
        perror("pid_d");
    }

    //Child D process
    if(pid_D == 0){
        sleep(1);
        printf("Terminé mi ejecución; pid %d.\n", getpid());
        printf("Pid de mi padre %d. \n\n", getppid());
        exit(1);
    }

    //Father process
    if (pid_L > 0){
        wait(&status);
        printf("Uno de mis hijos ha terminado su ejecución. \n\n");
    }

    return 0;
}