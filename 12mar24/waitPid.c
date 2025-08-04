#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

//father waits for children
//children execution order M, A, B
//A sleeps 10 seconds and prints its pid, returns 10
//B prints its pid, returns 0
//M sleeps 3 seconds and prints pid, returns 3
int main(){
    pid_t pid_A, pid_B, pid_M;
    int statusM, statusA, statusB;

    pid_M = fork();
    if (pid_M < 0){
        perror("pid_m");
    }

    //Child M process
    if(pid_M == 0){
        sleep(3);
        printf("Hijo M, PID: %d.\n", getpid());
        exit(3);
    }

    pid_A = fork();
    if (pid_A < 0){
        perror("pid_a");
    }

    //Child A process
    if(pid_A == 0){
        waitpid(pid_M, &statusM, 0);
        sleep(10);
        printf("Hijo A, PID: %d.\n", getpid());
        exit(10);
    }

    pid_B = fork();
    if (pid_B < 0){
        perror("pid_b");
    }

    //Child B process
    if(pid_B == 0){
        waitpid(pid_A, &statusA, 0);
        printf("Hijo B, PID: %d.\n", getpid());
        exit(0);
    }

    //Father process
    if (pid_A > 0 && pid_B > 0 && pid_M > 0) {
        int j = 0;

        waitpid(pid_M, &statusM, 0);
        
        if (WIFEXITED(statusM)) {
            j++;
            printf("M finished with status: %d\n", WEXITSTATUS(statusM));
        }

        waitpid(pid_A, &statusA, 0);

        if (WIFEXITED(statusA)) {
            j++;
            printf("A finished with status: %d\n", WEXITSTATUS(statusA));
        }

        waitpid(pid_B, &statusB, 0);

        if (WIFEXITED(statusB)) {
            j++;
            printf("B finished with status: %d\n", WEXITSTATUS(statusB));
        }

        printf("%d hijos terminaron correctamente el proceso.\n\n", j);
    }


    return 0;
}