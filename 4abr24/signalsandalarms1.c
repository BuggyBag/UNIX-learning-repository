#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

void signal_handler(int sigint){
    printf("El usuario presionó CTRL+C. \n");
    sleep(3);
}

int main(void){

    signal(SIGINT, signal_handler);

    for(int i = 0;; i++){
        printf("Mi ID es: %d\n", getpid());
    }

    return 0;
}