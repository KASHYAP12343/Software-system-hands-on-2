/*
 ============================================================================
 Name        : 19e.c
 Author      : Kashyap Dhameliya
 Roll Number : MT2025063
 Description : Create a FIFO file by
               e. mkfifo library function
 Date        : 22 Sep, 2025
 ============================================================================
*/

#include <sys/types.h>
#include <sys/stat.h>

int main() {
    mkfifo("19_fifo_mkfifo_lib", 0666);
    return 0;
}

/* 
 ls -l | grep '19_fifo'
prw-rw-r-- 1 kashyapd kashyapd     0 Oct  1 23:15 19_fifo_mkfifo_lib

*/
