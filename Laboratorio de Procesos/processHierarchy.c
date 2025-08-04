#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 1
#define ERROR -1

int SIZE = 10;
char pathN[] = "/home/carlos/Desktop/Laboratorio de Procesos/N.dat";
char pathM[] = "/home/carlos/Desktop/Laboratorio de Procesos/M.dat";

int ErrorManagement(int var){
  if (var < 0){

    printf("Ocurrió un error: ");

    switch(errno){
      case EAGAIN:
        printf("Archivo bloqueado. \n");
        return ERROR;
      case EACCES:
        printf("Problema de permisos del archivo.\n");
        return ERROR;
      case EBADF:
        printf("Mal descriptor del archivo.\n"); 
        return ERROR;
      default:
        printf("Error desconocido. \n");  
        return ERROR;
      }
  }

  return SUCCESS;
}

int main(void){

    int fd, n, m;
    pid_t pid_n, pid_m;
    int even[SIZE], odd[SIZE], sum[SIZE];

    pid_n = fork();

    if (pid_n == ERROR) {
        perror("N fork");
        exit(1);
    } else if (pid_n == 0){
        printf("\n N child \n\n");
        
        for (int i = 0; i < SIZE; i++){
            even[i] = 2*(i+1);
            printf("%d ", even[i]);
        }

        printf("\n");

        fd = creat(pathN, 0777);

        if (ErrorManagement(fd) == SUCCESS){
          printf("Archivo creado con éxito. \n");
        } else {
          printf("No se pudo crear el archivo. \n");
        }

        close(fd);

        fd = open(pathN, 2);

        if (ErrorManagement(fd) != SUCCESS){
          perror("\t debug");
          printf("\t Ending process... \n\n");
          exit(1);
        }

        n = write(fd, even, sizeof(even));
        if (ErrorManagement(n) == SUCCESS){
            printf("Escritura exitosa en archivo. \n");
        }

        close(fd);
        exit(1);
    }

    pid_m =fork();

    if (pid_m == ERROR) {
        perror("M fork");
        exit(1);
    } else if (pid_m == 0){
        printf("\n M child \n\n");
        for (int i = 0; i < SIZE; i++){
            odd[i] = (2*i)+1;
            printf("%d ", odd[i]);
        }

        printf("\n");

        fd = creat(pathM, 0777);
        
        if (ErrorManagement(fd) == SUCCESS){
          printf("Archivo creado con éxito. \n");
        } else {
          printf("No se pudo crear el archivo. \n");
        }

        close(fd);

        fd = open(pathM, 2);

        if (ErrorManagement(fd) != SUCCESS){
          perror("\t debug");
          printf("\t Ending process... \n\n");
          exit(1);
        }

        n = write(fd, odd, sizeof(odd));
        if (ErrorManagement(n) == SUCCESS){
            printf("Escritura exitosa en archivo. \n");
        }

        close(fd);
        exit(1);
    }

    sleep(3);

    printf("\n");

    fd = open(pathN, 2);
    ErrorManagement(fd);

    m = (int)read(fd, even, sizeof(even));
    if (ErrorManagement(m) != SUCCESS){
        printf("\n Error al leer archivo. \n");
        exit(0);
    }

    fd = open(pathM, 2);
    ErrorManagement(fd);

    m = read(fd, odd, sizeof(odd));
    if (ErrorManagement(m) != SUCCESS){
        printf("\n Error al leer archivo. \n");
        exit(0);
    }

    close(fd);

    for (int i = 0; i < SIZE; i++){
        sum[i] = even[i] +odd[i];
        printf("%d ", sum[i]);
    }

    printf("\n\n");

    return 0;
}