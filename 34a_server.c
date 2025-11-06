/*============================================================================
Name : 34a_server.c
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
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int n;

    while (1) {
        n = read(client_socket, buffer, BUFFER_SIZE);
        if (n <= 0) {
            printf("Client disconnected.\n");
            break;
        }

        buffer[n] = '\0';
        printf("Client [%d] says: %s\n", getpid(), buffer);

        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client [%d] requested to close connection.\n", getpid());
            break;
        }

        char reply[BUFFER_SIZE];
        snprintf(reply, sizeof(reply), "Server (PID %d) received: %.900s", getpid(), buffer);
        send(client_socket, reply, strlen(reply), 0);
    }

    close(client_socket);
    printf("Client handler [%d] exited.\n", getpid());
    exit(0);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Ignore SIGCHLD to avoid zombie processes
    signal(SIGCHLD, SIG_IGN);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Concurrent server listening on port %d...\n", PORT);

    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected. Forking child process...\n");

        pid_t pid = fork();
        if (pid == 0) {
            close(server_fd); // Child doesn’t need listening socket
            handle_client(client_socket);
        } else if (pid > 0) {
            close(client_socket); // Parent doesn’t need client socket
        } else {
            perror("Fork failed");
            close(client_socket);
        }
    }

    close(server_fd);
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
