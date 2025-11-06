/*============================================================================
Name : 33_client.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description :33. Write a program to communicate between two machines using socket.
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
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Enter server IP address here
    char server_ip[20];
    printf("Enter server IP: ");
    scanf("%s", server_ip);

    if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection Failed");
        exit(EXIT_FAILURE);
    }

    // Send message
    char *msg = "Hello from client!";
    send(sock, msg, strlen(msg), 0);

    // Receive reply
    read(sock, buffer, BUFFER_SIZE);
    printf("Message from server: %s\n", buffer);

    close(sock);
    return 0;
}
/* cc 33_client.c -o client
kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/kashyap/hands-on-2$ ./client
Enter server IP: 127.0.0.1             
Message from server: Hello from server!
*/
