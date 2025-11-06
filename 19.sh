#
# ============================================================================
# Name        : 19abc.sh
# Author      : Kashyap Dhameliya
# Roll Number : MT2025063
# Description : Create a FIFO file by
#               a. mknod command
#               b. mkfifo command
#               c. use strace command to find out, which command (mknod or mkfifo) is better.
# Date        : 27 Sep, 2025
# ============================================================================



#!/bin/bash

mknod 19_fifo_mknod_cmd p

mkfifo 19_fifo_mkfifo_cmd

strace mknod mypipe1 p

