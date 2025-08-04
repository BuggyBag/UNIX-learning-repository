#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

int counter = 0;
#define N_THREADS 1000

// declare the semaphore as a global variable
// so that the threads can use it
sem_t semaphore;

void* increase_counter(void* arg) {
    for (int i = 0; i < 1000; i++) {
        sem_wait(&semaphore); // wait until semaphore is free
        counter = counter + 1;
        sem_post(&semaphore); // release semaphore after computations
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t thread_ids[N_THREADS];
    
    sem_init(&semaphore, 0, 1); // Initialize semaphore
    
    // multiple children
    for (int i = 0; i < N_THREADS; i++){
        pthread_create(&thread_ids[i], NULL, increase_counter, NULL);
    }
    
    // wait for children
    for (int i = 0; i < N_THREADS; i++){
        pthread_join(thread_ids[i], NULL);
    }
    
    // destroy semaphore
    sem_destroy(&semaphore);
    
    printf("El valor final del contador es %d\n", counter);
    return 0;
}