#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

char getName(){
    char name;

    do{
        prinf("\n Select a child (Z / T): ");
        scanf(" %c", &name);

        if (name == 'Z' || name == 'z'){
            return 'Z';
        } else if (name == 'T' || name == 't'){
            return 'T';
        } else {
            printf("\n Not in the options: Z / T ");
        }

    }while(1);
}

int getSignal(){
    int sig;

    do{
        prinf("\n Select a signal (1 / 2): ");
        scanf(" %d", &sig);

        if (sig == 1 || sig == 2){
            break;
        } else {
            printf("\n Not in the options: 1 / 2 ");
        }

    }while(1);

    return sig;
}

void * endProcess(int sigint){
    printf("\n\n Fin del proceso...");
    
}

void * sig_one_handler(int signum){

}

void * sig_two_handler(int signum){
    
}

void sendSignal(char name, pid_t pid){
    if (name == 'Z'){
        kill(pid, SIGUSR1);
    } else {
        
    }
}

int main(void){

    printf("\t INFINITE LOOP CODE \n");

    signal(SIGINT, endProcess);
    signal(SIGUSR1, sig_one_handler); // Register signal 1 handler
    signal(SIGUSR2, sig_two_handler); // Register signal 2 handler

    pid_t pid_Z, pid_T;
    int status_Z, status_T;

    char name;
    int sig;

    //create child Z
    pid_Z = fork();

    //child Z's code
    if (pid_Z == 0){
        
        

        exit(1);
    }

    //create child T
    pid_T = fork();

    //child T's code
    if (pid_T == 0){


        exit(1);
    }

    //infinite loop
    while(1){
        name = getName();
        sig = getSignal();
        
        if (name == 'Z'){
            
        }

    }

    return 0;
}