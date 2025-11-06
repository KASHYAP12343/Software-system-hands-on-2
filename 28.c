/*============================================================================
Name : 28.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 28. Write a program to change the existing message queue permission using msqid_ds structure.
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msgid;
    struct msqid_ds buf;

    // Generate the same key as earlier
    key = ftok(".", 1);

    // Get the queue (already created earlier)
    msgid = msgget(key, 0666 | IPC_CREAT);

    // Get current info about the message queue
    msgctl(msgid, IPC_STAT, &buf);

    printf("Current permissions: %o\n", buf.msg_perm.mode);

    // Change permissions (e.g., 0777)
    buf.msg_perm.mode = 0777;

    // Apply changes
    msgctl(msgid, IPC_SET, &buf);

    // Verify
    msgctl(msgid, IPC_STAT, &buf);
    printf("Updated permissions: %o\n", buf.msg_perm.mode);

    return 0;
}
/* ./a.out
Current permissions: 666
Updated permissions: 777
kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/kashyap/hands-on-2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0xffffffff 0          kashyapd   666        0            0           
0x010341b1 1          kashyapd   777        0            0           

*/
