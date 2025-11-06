
/*============================================================================
Name : 21.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 21. Write two programs so that both can communicate by FIFO - Two way communications.
Date: 29th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    char *fifo1 = "/tmp/fifo1";
    char *fifo2 = "/tmp/fifo2";
    char buf[100];

    mkfifo(fifo1, 0666);
    mkfifo(fifo2, 0666);

    int fd_read  = open(fifo1, O_RDONLY);
    int fd_write = open(fifo2, O_WRONLY);

    while (1) {
        // receive message
        read(fd_read, buf, sizeof(buf));
        printf("Prog1: %s", buf);

        // send message
        printf("You (prog2): ");
        fgets(buf, sizeof(buf), stdin);
        write(fd_write, buf, sizeof(buf));
    }

    close(fd_write);
    close(fd_read);
    return 0;
}
/*./a.out
hi
Prog1: fine?
You (prog2): Prog1: hi
*/
