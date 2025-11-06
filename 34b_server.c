/*============================================================================
Name : 34b_server.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description :34. Write a program to create a concurrent server.
 b. use pthread_create
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void* client_handler(void* arg) {
    int client_sock = *((int*)arg);
    free(arg);

    char buffer[BUFFER_SIZE];
    int n;

    while ((n = read(client_sock, buffer, sizeof(buffer)-1)) > 0) {
        buffer[n] = '\0';
        printf("Client: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            write(client_sock, "Goodbye!\n", 9);
            break;
        }

        write(client_sock, buffer, strlen(buffer)); // echo back
    }

    close(client_sock);
    printf("Client disconnected.\n");
    pthread_exit(NULL);
}

int main() {
    int server_sock, *client_sock_ptr;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    pthread_t tid;

    // Create socket
    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen
    if (listen(server_sock, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        client_sock_ptr = malloc(sizeof(int));
        *client_sock_ptr = accept(server_sock, (struct sockaddr*)&client_addr, &client_len);
        if (*client_sock_ptr == -1) {
            perror("accept");
            free(client_sock_ptr);
            continue;
        }

        printf("Client connected.\n");

        // Create thread to handle client
        if (pthread_create(&tid, NULL, client_handler, client_sock_ptr) != 0) {
            perror("pthread_create");
            close(*client_sock_ptr);
            free(client_sock_ptr);
        }

        pthread_detach(tid); // resources freed automatically on thread exit
    }

    close(server_sock);
    return 0;
}

/*cc 34b_server.c -o server
./server
Server listening on port 8080...
Client connected.
Client: heh
Client: new

*/
