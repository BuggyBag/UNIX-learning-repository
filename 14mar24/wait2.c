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
    pid_t pid_B, pid_C, pid_E;
    int statusB, statusC, statusE;

    pid_B = fork();
    if (pid_B < 0){
        perror("pid_E");
    } else if (pid_B == 0){
        sleep(3);
        return 1;
    }
    
    pid_C = fork();
    if (pid_C < 0){
        perror("pid_E");
    } else if (pid_C == 0){
        sleep(1);
        return 2;
    }

    pid_E = fork();
    if (pid_E < 0){
        perror("pid_E");
    } else if (pid_E == 0){
        return 3;
    }

    waitpid(pid_B, &statusB, 0);
    printf("Valor de retorno de B: %d. \n", WEXITSTATUS(statusB));

    waitpid(pid_C, &statusC, 0);
    printf("Valor de retorno de C: %d. \n", WEXITSTATUS(statusC));
    
    waitpid(pid_E, &statusE, 0);
    printf("Valor de retorno de E: %d. \n", WEXITSTATUS(statusE));

    return 0;
}