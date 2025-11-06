/*============================================================================
Name : 22.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 22. Write a program to wait for data to be written into FIFO within 
              10 seconds, use select system call with FIFO.
Date: 29th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define FIFO_NAME "myfifo"

int main() {
    int fd;
    char buffer[1024];
    fd_set readfds;
    struct timeval timeout;
    int ret;

    // Create FIFO if it does not exist
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        if (errno != EEXIST) {
            perror("mkfifo");
            exit(1);
        }
    }

    printf("Opening FIFO for reading...\n");
    fd = open(FIFO_NAME, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Prepare for select()
    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    timeout.tv_sec = 10;   // Wait for 10 seconds
    timeout.tv_usec = 0;

    printf("Waiting for data on FIFO (10 seconds)...\n");
    ret = select(fd + 1, &readfds, NULL, NULL, &timeout);

    if (ret == -1) {
        perror("select");
        close(fd);
        exit(1);
    } else if (ret == 0) {
        printf("Timeout: No data written into FIFO within 10 seconds.\n");
    } else {
        if (FD_ISSET(fd, &readfds)) {
            int n = read(fd, buffer, sizeof(buffer) - 1);
            if (n > 0) {
                buffer[n] = '\0';
                printf("Data read from FIFO: %s\n", buffer);
            } else {
                printf("No data available (writer closed FIFO).\n");
            }
        }
    }

    close(fd);
    return 0;
}
/*echo "hi" > myfifo*/
/*./a.out
Opening FIFO for reading...
Waiting for data on FIFO (10 seconds)...
Data read from FIFO: hi
*/
