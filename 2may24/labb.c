#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

int counter = 0;
pthread_mutex_t mutex;

void increase_counter(){
    pthread_mutex_lock( &mutex ); 
    // ---------- Critical region.
    counter++;
    // ---------- En of the critical region.
    pthread_mutex_unlock( &mutex ); 
}

void * print_odd(void* arg){
    do{
        if (counter%2 != 0){
            printf("Hilo impar: %d\n", counter);
            increase_counter(); 
        }
    }while(1);
}

void * print_even(void* arg){
    do{
        if (counter%2 == 0){
            printf("Hilo par: %d\n", counter);
            increase_counter();
        }

        if (counter > 100){
            kill(getpid(), SIGKILL);
        }
    }while(1);
}


int main(){
    pthread_t thread_1, thread_2;
    
    // Create the mutex.
    pthread_mutex_init( &mutex, 0 );
    
    pthread_create(&thread_1, NULL, print_odd, NULL);
    pthread_create(&thread_2, NULL, print_even, NULL);
    
    pthread_join(thread_1, NULL);
    pthread_join(thread_2, NULL);
    
    // Destroy the mutex.
    pthread_mutex_destroy( &mutex );
    
    printf("El valor final del contador es %d\n", counter);
    return 0;
}