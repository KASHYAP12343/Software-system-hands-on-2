/*
 ============================================================================
 Name        : 19d.c
 Author      : Kashyap Dhameliya
 Roll Number : MT2025063
 Description : Create a FIFO file by
               d. mknod system call
 Date        : 25 Sep, 2025
 ============================================================================
*/

#include <sys/types.h>
#include <sys/stat.h>

int main() {
    mknod("19_fifo_mknod", S_IFIFO | 0666, 0);
    return 0;
}

/* Output : 
./a.out
ls -l | grep '19_fifo_mknod'
prw-rw-r-- 1 kashyapd kashyapd     0 Sep 21 23:12 19_fifo_mknod

*/
