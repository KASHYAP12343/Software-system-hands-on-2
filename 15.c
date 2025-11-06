/*============================================================================
Name : 15.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 15. Write a simple program to send some data from parent to the child process.
Date: 26th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2];  // file descriptors: fd[0] = read end, fd[1] = write end
    pid_t pid;
    char buffer[100];

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {  
        // --- Child process ---
        close(fd[1]); 

        read(fd[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        close(fd[0]);
    }
    else {  
        // --- Parent process ---
        const char *msg = "Hello from parent!";
        close(fd[0]); 

        write(fd[1], msg, strlen(msg) + 1);
        close(fd[1]);
    }

    return 0;
}
/*./a.out 
Child received: Hello from parent!
*/
