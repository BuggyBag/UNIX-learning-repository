#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

int array[12] = {0};
int array1[4], array2[4], array3[4];
int found_flag = 0, value;

int counter(int i){
    if (i == 3){
        return 0;
    } else {
        return ++i;
    }
}

void *verifyFirstPartition(){
    int i = 0;

    while(1){
        array1[i] = array[i];

        if (array1[i] != 0){
            if (i == 3){
                found_flag = 1;
                value = array1[i];
                break;
            }
        } else if (found_flag != 0){
            pthread_exit(NULL);
        }

        i = counter(i);
    }
}

void *verifySecondPartition(){
    int i = 0;

    while(1){
        array2[i] = array[i+4];

        if (array2[i] != 0){
            if (i == 3){
                found_flag = 1;
                value = array2[i];
                break;
            }
        } else if (found_flag != 0){
            pthread_exit(NULL);
        }
        
        i = counter(i);
    }

}

void *verifyThirdPartition(){
    int i = 0;

    while(1){
        array3[i] = array[i+8];

        if (array3[i] != 0){
            if (i == 3){
                found_flag = 1;
                value = array3[i];
                break;
            }
        } else if (found_flag != 0){
            pthread_exit(NULL);
        }

        i = counter(i);
    }
}

void* loop(){
    for(int i = 0;; i++){
        if (found_flag != 0){
            pthread_exit(NULL);
        }

        printf("Add a number: ");
        scanf("%d", &array[i]);
    }
}

int main(void){
    pthread_t thread_a, thread_b, thread_c, thread;
    int state_a, state_b, state_c;

    for(int i = 0; i < 4; i++){
        array1[i] = array[i];
        array2[i] = array[i+4];;
        array3[i] = array[i+8];;
    }

    pthread_create( &thread_a, NULL, verifyFirstPartition, NULL );
    pthread_create( &thread_b, NULL, verifySecondPartition, NULL );
    pthread_create( &thread_c, NULL, verifyThirdPartition, NULL );

    pthread_create( &thread, NULL, loop, NULL );

    pthread_join(thread_a, NULL);
    pthread_join(thread_b, NULL);
    pthread_join(thread_c, NULL);  

    pthread_join(thread, NULL);
    printf("\n Number found: %d \n", value);

    return 0;
}