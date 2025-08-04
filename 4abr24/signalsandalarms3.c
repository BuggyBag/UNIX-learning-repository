#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

void signalMessage(int n, int pid, int ppid){
    printf("Recibí la señal SIGUSR%d. Mi PID es: %d. El PID de mi padre es: %d \n", n, pid, ppid);
}

void sig_one_handler(int signum) {
    signalMessage(1, getpid(), getppid());
}

void sig_two_handler(int signum) {
    signalMessage(2, getpid(), getppid());
}

void alarm_handler(int signum) {
    printf("Alarma recibida después de 3 segundos.\n");
}

int main() 
{
    pid_t pid_A, pid_C;
    int status_A, status_C;

    signal(SIGUSR1, sig_one_handler); // Register signal 1 handler
    signal(SIGUSR2, sig_two_handler); // Register signal 2 handler
    signal(SIGALRM, alarm_handler); // Register alarm signal handler

    pid_A = fork();

    if (pid_A == 0){
        // child process
        
        pid_C = fork();
        if(pid_C == 0){
            // child process
            pause();
            return 0;
        }

        pause();
        kill(pid_C, SIGUSR2);
        waitpid(pid_C, &status_C, 0);
        return 0;
    } 

    // father process
    alarm(3);
    pause();
    kill(pid_A, SIGUSR1);
    waitpid(pid_A, &status_A, 0);
    printf("Mis hijos han terminado.\n");

    return 0;
}