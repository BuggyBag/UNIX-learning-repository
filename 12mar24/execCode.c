#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int main() {
    int status;
    
    // father process
    
    execl("/home/carlos/Desktop/Laboratorios/12mar24/route/helloWorld", "", NULL);
    perror("excecl ha fallado");
    
    return 0;
}