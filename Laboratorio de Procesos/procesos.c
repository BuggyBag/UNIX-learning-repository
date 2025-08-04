#include "syscall.h"

void arraySum(){
    
    int sum[SIZE], even[SIZE], odd[SIZE];

    readDocument(even, pathN);
    readDocument(odd, pathM);

    printf("\n\n");

    for (int i = 0; i < SIZE; i++){
        sum[i] = even[i] + odd[i];
        printf("%d ", sum[i]);
    }

    printf("\n");
}

void addToEvenArray(int array[]){
    printf(" N child \n\n");
    
    for (int i = 0; i < SIZE; i++){
        array[i] = 2*(i+1);
        printf("%d ", array[i]);
    }

    printf("\n");
    createFile(pathN);

    writeFile(array, pathN, SIZE * sizeof(*array));
}

void addToOddArray(int array[]){
    printf("\n M child \n\n");
    
    for (int i = 0; i < SIZE; i++){
        array[i] = (2*i) + 1;
        printf("%d ", array[i]);
    }

    printf("\n");
    createFile(pathM);

    writeFile(array, pathM, SIZE * sizeof(*array));
}

int main(void){

    pid_t pid_n, pid_m;
    int even[SIZE], odd[SIZE];

    pid_n = fork();

    if (pid_n == ERROR) {
        perror("N fork");
        exit(1);
    } else if (pid_n == 0){
        addToEvenArray(even);
        exit(1);
    }

    pid_m =fork();

    if (pid_m == ERROR) {
        perror("M fork");
        exit(1);
    } else if (pid_m == 0){
        sleep(2);
        addToOddArray(odd);
        exit(1);
    }

    sleep(3);
    arraySum();
    printf("\n\n");

    return 0;
}