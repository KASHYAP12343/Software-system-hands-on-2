/*============================================================================
Name : 34a_client.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : a program to create a concurrent server.
 a. use fork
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

    char server_ip[20];
    printf("Enter server IP: ");
    scanf("%s", server_ip);

    if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address");
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server.\nType messages below (type 'exit' to quit):\n");

    while (1) {
        char msg[BUFFER_SIZE];
        printf("> ");
        getchar(); // consume newline left by scanf (optional if not needed)
        fgets(msg, sizeof(msg), stdin);

        // Remove newline at end
        msg[strcspn(msg, "\n")] = '\0';

        // Send message
        send(sock, msg, strlen(msg), 0);

        // Exit condition
        if (strcmp(msg, "exit") == 0)
            break;

        // Receive reply
        int n = read(sock, buffer, BUFFER_SIZE);
        if (n > 0) {
            buffer[n] = '\0';
            printf("Server reply: %s\n", buffer);
        } else if (n == 0) {
            printf("Server closed the connection.\n");
            break;
        } else {
            perror("Read failed");
            break;
        }
    }

    close(sock);
    printf("Disconnected from server.\n");
    return 0;
}
/*cc 34a_server.c -o server
 * ./server
Concurrent server listening on port 8080...
New client connected. Forking child process...
Client [14174] says: hey
New client connected. Forking child process...
Client [14183] says: another
*/
~      
