/*
 * vuln_echo_server.c - Vulnerable Echo Server (similar to charechod)
 * 
 * This program opens a network port and echoes back any data sent to it.
 * It contains a deliberate buffer overflow vulnerability for educational
 * purposes in the context of hardware security research.
 * 
 * VULNERABILITY: The recv() call reads up to 1024 bytes into a 64-byte
 * stack buffer, allowing a stack-based buffer overflow attack.
 * 
 * Compile WITHOUT protections (for demonstration):
 *   gcc -fno-stack-protector -no-pie -g -o vuln_echo vuln_echo_server.c
 * 
 * Usage: ./vuln_echo [port]
 *   Default port: 9999
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define DEFAULT_PORT 9999
#define RECV_SIZE 1024

void handle_client(int client_fd) {
    char buffer[64];  /* Small buffer - vulnerability: recv reads more than buffer can hold */
    ssize_t bytes_received;

    printf("[*] Client connected, waiting for data...\n");

    /* VULNERABLE: Reading up to RECV_SIZE (1024) bytes into a 64-byte buffer */
    bytes_received = recv(client_fd, buffer, RECV_SIZE, 0);

    if (bytes_received > 0) {
        printf("[*] Received %zd bytes, echoing back...\n", bytes_received);
        send(client_fd, buffer, bytes_received, 0);
    }

    close(client_fd);
    printf("[*] Client disconnected.\n");
}

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int port = DEFAULT_PORT;
    int opt = 1;

    if (argc > 1) {
        port = atoi(argv[1]);
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    printf("[*] Echo server listening on port %d\n", port);
    printf("[*] Waiting for connections...\n");

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        printf("[*] Connection from %s:%d\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        handle_client(client_fd);
    }

    close(server_fd);
    return 0;
}
