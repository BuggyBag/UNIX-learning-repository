#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

#define SIZE 5
int array[SIZE] = {0};

void* infiniteLoop(){
    int i = 0;
    
    while(1){
        if (array[i] != 0){
            printf("\n Valor en la posición %d: %d.", i+1, array[i]);

            if (i >= 4 ){   
                pthread_exit(NULL);
            } else {
                array[i] = 0;
            }
        }

        if (i >= 4){
            i = 0;
        } else {
            i++;
        }
    }
}

int main(void){
    pthread_t thread;
    int state;

    pthread_create(&thread, NULL, infiniteLoop, NULL);

    for(int i = 0; i < SIZE; i++){
        printf("\n Ingresa el valor %d en el arreglo: ", i+1);
        scanf("%d", &array[i]);
    }

    pthread_join(thread, NULL);
    printf("\n Hemos terminado. \n");

    return 0;
}