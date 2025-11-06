/*============================================================================
Name : 14.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 14. Write a simple program to create a pipe, write to the pipe, read from pipe and display on the monitor.
Date: 26th Sep, 2025
============================================================================
*/
#include<stdio.h>
#include<unistd.h>
#include<string.h>
int main()
{
	int fd[2];
	char msg[]="hello its PIPE";
	char buffer[100];
	 
	if(pipe(fd)== -1){
		perror("pipe");
		return 1;
	}
	write(fd[1],msg,strlen(msg)+1);
	read(fd[0],buffer,sizeof(buffer));
	printf("message read from pipe : %s \n",buffer);
	return 0;
}
/*output:- ./a.out
message read from pipe : hello its PIPE 
*/
