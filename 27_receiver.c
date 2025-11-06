/*============================================================================
Name : 27_receiver.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description :7. Write a program to receive messages from the message queue.
 a. with 0 as a flag
 b. with IPC_NOWAIT as a flag
Date: 30th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

#define MAX 100

struct msgbuf {
    long mtype;
    char mtext[MAX];
};

int main() {
    key_t key;
    int msgid, choice;
    struct msgbuf message;

    key = ftok(".", 'b');
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("1. Blocking Receive\n");
    printf("2. Non-Blocking Receive\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            if (msgrcv(msgid, &message, sizeof(message.mtext), 1, 0) == -1) {
                perror("msgrcv");
            } 
	    else {
                printf("Received (blocking): %s\n", message.mtext);
            }
            break;

        case 2:
            if (msgrcv(msgid, &message, sizeof(message.mtext), 1, IPC_NOWAIT) == -1) {
                if (errno == ENOMSG) {
                    printf("No message available (non-blocking).\n");
                }
		else {
                    perror("msgrcv");
                }
            }
	    else {
                printf("Received (non-blocking): %s\n", message.mtext);
            }
            break;

        default:
            printf("Invalid choice\n");
    }

    msgctl(msgid, IPC_RMID, NULL);
    return 0;
}

/* Output : 
./receiver
1. Blocking Receive
2. Non-Blocking Receive
Enter choice: 1
Received (blocking): Hello from Sender!
kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/hands-on-2$ ./receiver
1. Blocking Receive
2. Non-Blocking Receive
Enter choice: 2
No message available (non-blocking).
kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/hands-on-2$ ./receiver
1. Blocking Receive
2. Non-Blocking Receive
Enter choice: 2
Received (non-blocking): Hello from Sender!

*/
