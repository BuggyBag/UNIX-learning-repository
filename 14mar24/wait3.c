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
    pid_t pid_A, pid_B, pid_C, pid_D;
    int statusA, statusB, statusC, statusD;

    pid_A = fork();
    if (pid_A < 0){
        perror("pid_a");
    } else if (pid_A == 0){
        pid_D = fork();
        if (pid_D < 0){
            perror("pid_d");
        } else if (pid_D == 0) {
            printf("Soy D, pid %d, pid de mi padre %d. \n", getpid(), getppid());
            execl("/bin/ls", "ls", NULL);
        }

        waitpid(pid_D, &statusD, 0);
        printf("Soy A, pid %d, pid de mi padre %d. \n", getpid(), getppid());
        execl("/bin/rm", "rm","-r", "new_folder", NULL);
    }

    waitpid(pid_A, &statusA, 0);
    pid_C = fork();
    if (pid_C < 0){
        perror("pid_c");
    } else if (pid_C == 0){
        printf("Soy C, pid %d, pid de mi padre %d. \n", getpid(), getppid());
        execl("/bin/ls", "ls", NULL);
    }

    waitpid(pid_C, &statusC, 0);
    pid_B = fork();
    if (pid_B < 0){
        perror("pid_b");
    } else if (pid_B == 0){
        printf("Soy B, pid %d, pid de mi padre %d. \n", getpid(), getppid());
        execl("/bin/mkdir", "mkdir", "new_folder", NULL);
    }

    waitpid(pid_B, &statusB, 0);
    printf("Soy M; pid %d. \n", getpid());
    execl("/bin/ls", "ls", NULL);

    return 0;
}