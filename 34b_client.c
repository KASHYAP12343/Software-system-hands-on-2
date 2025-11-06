/*============================================================================
Name : 34b_client.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 34. Write a program to create a concurrent server.
 b. use pthread_create
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY; // connect to localhost

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("Connected to server.\n");

    while (1) {
        printf("Enter message: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // remove newline

        send(sock, buffer, strlen(buffer), 0);

        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        int n = recv(sock, buffer, sizeof(buffer)-1, 0);
        buffer[n] = '\0';
        printf("Server replied: %s\n", buffer);
    }

    close(sock);
    return 0;
}

/*cc 34b_client.c -o client
 ./client
Connected to server.
Enter message: heh
Server replied: heh
Enter message: new
Server replied: new

*/
