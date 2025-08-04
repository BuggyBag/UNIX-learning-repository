#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

int generateRandomNumber(int start, int end) {
    return random() % (end-start+1) + start;
}

int main()
{
    pid_t pid_A, pid_B, pid_C;
    int n, m, fd, status;

    srandom(time(NULL)); 

    pid_A = fork();

    //Child A process
    if(pid_A == 0){
        int num = generateRandomNumber(1, 10);
        printf("Hijo A, PID: %d.\n", getpid());
        printf("Número aleatorio: %d.\n\n", num);
        return(0);
    }

    pid_B = fork();

    //Child B process
    if(pid_B == 0){
        int num = generateRandomNumber(100, 120);
        printf("Hijo B, PID: %d.\n", getpid());
        printf("Número aleatorio: %d.\n\n", num);
        return(0);
    }

    pid_C = fork();

    //Child C process
    if(pid_C == 0){
        int num = generateRandomNumber(200, 530);
        printf("Hijo C, PID: %d.\n", getpid());
        printf("Número aleatorio: %d.\n\n", num);
        return(0);
    }

    //Father process
    if (pid_A > 0) {
        int j = 0;
            
        for(int i = 0; i < 3; i++){
            wait(&status);
                
            if (WEXITSTATUS(status) == 0){
                    j++;
            }
        }
            
        printf("%d hijos terminaron correctamente el proceso.\n\n", j);
    }

    return 0;
}