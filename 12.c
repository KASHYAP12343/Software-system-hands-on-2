/*============================================================================
Name : 12.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 12. Write a program to create an orphan process. Use kill system call to send SIGKILL signal to the parent process from the child process.
Date: 25th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {  
        // Child process
        printf("Child: PID = %d, Parent PID = %d\n", getpid(), getppid());

        // Kill parent
        kill(getppid(), SIGKILL);
        printf("Child: Sent SIGKILL to parent.\n");

        // Sleep to allow parent to die
        sleep(2);

        // Now the child is an orphan (adopted by init/systemd)
        printf("Child: Now orphan, new Parent PID = %d\n", getppid());

        // Keep running so you can see it’s alive
        sleep(5);
        printf("Child: Exiting.\n");
    } 
    else {  
        // Parent process
        printf("Parent: PID = %d, Child PID = %d\n", getpid(), pid);

        // Sleep so child gets a chance to kill it
        while (1) {
            sleep(1);
        }
    }

    return 0;
}
/* ./a.out
Parent: PID = 5608, Child PID = 5609
Child: PID = 5609, Parent PID = 5608
Child: Sent SIGKILL to parent.
Killed
kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/kashyap/hands-on-2$ Child: Now orphan, new Parent PID = 2451
Child: Exiting.
*/
