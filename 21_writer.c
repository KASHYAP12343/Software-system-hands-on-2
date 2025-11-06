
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

    int fd_write = open(fifo1, O_WRONLY);
    int fd_read  = open(fifo2, O_RDONLY);

    while (1) {
        // send message
        printf("You (prog1): ");
        fgets(buf, sizeof(buf), stdin);
        write(fd_write, buf, sizeof(buf));

        // receive message
        read(fd_read, buf, sizeof(buf));
        printf("Prog2: %s", buf);
    }

    close(fd_write);
    close(fd_read);
    return 0;
}
/*./aa.out
You (prog1): fine?
Prog2: hi
*/
