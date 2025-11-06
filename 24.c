/*============================================================================
Name : 24.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 24. Write a program to create a message queue and print the key and message queue id.
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

typedef struct mesg_buffer {
    long mesg_type;
    char mesg_text[100];
} mesg_buffer;

int main() {
    mesg_buffer message;

    // Generate unique key (using current directory as path, project id = 1)
    key_t key = ftok(".", 1);
    printf("Key for given path and project id is: %d\n", key);

    // Create message queue and get identifier
    int msgid = msgget(key, 0666 | IPC_CREAT);
    printf("Message queue id: %d\n", msgid);

    return 0;
}
/*./a.out
Key for given path and project id is: 16990641
Message queue id: 0 

ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x01030307 0          kashyapd   666        0            0
*/
