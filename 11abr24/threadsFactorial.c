#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

int first, second, third;
int partitionSize, number;

void getNumber(){

    
    while(1){
        printf("\n Type a multiple of 3 to calculate its factorial: ");
        scanf("%d", &number);

        if (number%3 == 0){
            partitionSize = (number/3);
            break;
        } else {
            printf("\n Not a multiple of 3; try again. \n");
        }
    }
}

long int factorial(int n, int stop){
    if (n == 0){
        return 1;
    } else if (n == stop){
        return stop;
    } else {
        return n * factorial(n-1, stop);
    }
}

void* firstFactorialPartition(){
    first = factorial(partitionSize, 0);
}

void* secondFactorialPartition(){
    second = factorial(number-partitionSize, partitionSize+1);
}

void* thirdFactorialPartition(){
    third = factorial(number, number-partitionSize+1);
}

int main(void){

    printf("\n Calculate the factorial numbers with partitions (only multiples of 3). \n\n");

    pthread_t thread_a, thread_b, thread_c;
    int state_a, state_b, state_c;

    while(1){
        char again;

        getNumber();

        pthread_create( &thread_a, NULL, firstFactorialPartition, NULL );
        pthread_create( &thread_b, NULL, secondFactorialPartition, NULL );
        pthread_create( &thread_c, NULL, thirdFactorialPartition, NULL );

        pthread_join(thread_a, NULL);
        pthread_join(thread_b, NULL);
        pthread_join(thread_c, NULL);

        long int factorial = first * second * third;
        
        printf("\n Factorial partitions are: %d, %d, %d", first, second, third);
        printf("\n The factorial of %d is %d. \n", number, factorial);

        printf("\n Would you like to calculate another factorial? [Y/n] ");
        scanf(" %c", &again);
        
        if (again != 'Y' && again != 'y'){
            printf("\n Ending program...\n");
            break;
        }
    }

    return 0;
}