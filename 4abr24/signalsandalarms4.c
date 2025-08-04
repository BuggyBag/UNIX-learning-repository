#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

void alarm_handler(int signum) {
    printf("\n Alarma recibida.\n\n");
    exit(1);
}

int main() 
{
    pid_t pid_B, pid_C;
    int status_B;

    signal(SIGALRM, alarm_handler); // Register alarm signal handler

    pid_B = fork();

    if (pid_B == 0){
        // child process
        pid_C = fork();

        if (pid_C == 0){
            // child process
            for (int i = 0;; i++){
                printf("Eseprando una señal.\n");
            }
        }

        sleep(1);
        kill(pid_C, SIGKILL);
        pause();
    }

    // father process
    alarm(5);
    waitpid(pid_B, &status_B, 0);

    return 0;
}