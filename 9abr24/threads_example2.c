/*
    Program that creates 10 theads that print Hola mundo.
*/
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define THREADS_NO 10

/* Print hello world and kill the thread. */
void* print_hello_world( void *args )
{
    printf( "Hola mundo.\n" );
    pthread_exit( NULL );
}


int main()
{
    pthread_t threads[THREADS_NO];
    int state, i;
    
    for(i=0; i < THREADS_NO; i++) 
    {
        // Thread creation
        pthread_create( &threads[i], NULL, print_hello_world, NULL );
        printf( "Main creo un hilo en la iteración %d.\n", i );
    }
    
    sleep(3);
    exit(0);
}