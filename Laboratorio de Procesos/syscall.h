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

void createFile(char fileName[]){

  int fd = creat(fileName, 0777);
  if (ErrorManagement(fd) == SUCCESS){
    printf("Archivo creado con éxito. \n");
  } else {
    printf("No se pudo crear el archivo. \n");
  }

  close(fd);
}

void writeFile(int array[], char * fileName, int size){
  int fd = open(fileName, 2);
  if (ErrorManagement(fd) != SUCCESS){
    perror("\t debug");
    printf("\t Ending process... \n\n");
    close(fd);
    exit(1);
  }

  int n = write(fd, array, size);

  if (ErrorManagement(n) == SUCCESS){
      printf("Escritura exitosa en archivo. \n");
  }

  close(fd);
}

void readDocument(int array[], char * fileName){
    
    int fd, m;

    fd = open(fileName, 2);
    ErrorManagement(fd);

    m = read(fd, array, SIZE * sizeof(*array));
    if (ErrorManagement(m) != SUCCESS){
        perror("\n Error al leer archivo:");
        close(fd);
        exit(0);
    } else {
      printf("\n Lectura exitosa de %s \n", fileName);
    }


    for(int i=0;i<SIZE;i++){
      printf("%d ", array[i]);
    }

    close(fd);   
}
