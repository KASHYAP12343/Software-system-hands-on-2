/*============================================================================
Name : 26.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 26. Write a program to send messages to the message queue. Check $ipcs -q.
Date: 30th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

typedef struct mesg_buffer {
    long mesg_type;
    char mesg_text[100];
} mesg_buffer;

int main() {
    key_t key;
    int msgid;
    mesg_buffer message;

    // Generate unique key (same as used when creating queue)
    key = ftok(".", 1);

    // Connect to the message queue
    msgid = msgget(key, 0666 | IPC_CREAT);

    // Prepare message
    message.mesg_type = 1;   // message type must be > 0
    printf("Enter a message: ");
    fgets(message.mesg_text, sizeof(message.mesg_text), stdin);

    // Send message to queue
    msgsnd(msgid, &message, sizeof(message.mesg_text), 0);

    printf("Message sent to queue: %s\n", message.mesg_text);

    return 0;
}
/*./a.out
Enter a message: hey how are you
Message sent to queue: hey how are you

kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/kashyap/hands-on-2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0xffffffff 0          kashyapd   666        0            0           
0x010341b1 1          kashyapd   666        200          2           

*/
