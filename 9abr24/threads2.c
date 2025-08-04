/*
    Program that creates 10 theads that print Hola mundo.
*/
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define THREADS_NO 10

/* Print if the number is even or odd. */

void* print_even( void *args )
{
    printf("Soy par.\n");
    pthread_exit( NULL );
}

void* print_odd( void *args )
{
    printf("Soy impar.\n");
    pthread_exit( NULL );
}


int main()
{
    pthread_t threads[THREADS_NO];
    int state, i;
    
    for(i=0; i < THREADS_NO; i++) 
    {
        if(i>0){
            pthread_join(threads[i-1], NULL);
        }

        printf( "Main creo un hilo en la iteración %d.\n", i+1 );

        // Thread creation
        if(i%2 != 0){
            pthread_create( &threads[i], NULL, print_even, NULL );
        } else {
            pthread_create( &threads[i], NULL, print_odd, NULL );
        }
        
    }
    
    pthread_join(threads[9], NULL);
    exit(0);
}