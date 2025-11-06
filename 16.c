/*============================================================================
Name : 16.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 16. Write a program to send and receive data from parent to child and vice versa. Use two-way communication.
Date: 26th Sep, 2025
============================================================================
*/
// bidirectional_pipe.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd1[2]; 
    int fd2[2]; 
    pid_t pid;
    char buffer[100];

    // create first pipe
    if (pipe(fd1) == -1) {
        perror("pipe1 failed");
        exit(1);
    }
    // create second pipe
    if (pipe(fd2) == -1) {
        perror("pipe2 failed");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // --- Child process ---
        close(fd1[1]);
        close(fd2[0]);

        // read message from parent
        read(fd1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        // send reply to parent
        const char *reply = "Hello parent, I got your message!";
        write(fd2[1], reply, strlen(reply) + 1);

        close(fd1[0]);
        close(fd2[1]);
    }
    else {
        // --- Parent process ---
        close(fd1[0]); 
        close(fd2[1]); 

        // send message to child
        const char *msg = "Hi child, this is your parent!";
        write(fd1[1], msg, strlen(msg) + 1);

        // read reply from child
        read(fd2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(fd1[1]);
        close(fd2[0]);
    }

    return 0;
}
/*./a.out 
Child received: Hi child, this is your parent!
Parent received: Hello parent, I got your message!
*/
