/*
 * Multi-Client Chat Application - Client
 * Language: C
 * Concepts: TCP/IP Socket Programming, pthread, pointers
 *
 * Compile:
 *   gcc client.c -o client -pthread
 *
 * Run:
 *   ./client
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NAME_SIZE 32

volatile sig_atomic_t running = 1;
int socket_fd = 0;
char name[NAME_SIZE];

void trim_newline(char *str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void handle_exit(int signal) {
    running = 0;
    close(socket_fd);
    exit(0);
}

void *send_message_handler(void *arg) {
    char message[BUFFER_SIZE];

    while (running) {
        fgets(message, BUFFER_SIZE, stdin);
        trim_newline(message);

        if (strcmp(message, "exit") == 0) {
            running = 0;
            close(socket_fd);
            exit(0);
        } else {
            send(socket_fd, message, strlen(message), 0);
        }

        memset(message, 0, BUFFER_SIZE);
    }

    return NULL;
}

void *receive_message_handler(void *arg) {
    char message[BUFFER_SIZE];

    while (running) {
        int receive = recv(socket_fd, message, BUFFER_SIZE, 0);

        if (receive > 0) {
            message[receive] = '\0';
            printf("%s", message);
        } else if (receive == 0) {
            printf("Disconnected from server.\n");
            running = 0;
            break;
        }

        memset(message, 0, BUFFER_SIZE);
    }

    return NULL;
}

int main() {
    struct sockaddr_in server_addr;

    signal(SIGINT, handle_exit);

    printf("Enter your name: ");
    fgets(name, NAME_SIZE, stdin);
    trim_newline(name);

    if (strlen(name) < 2 || strlen(name) >= NAME_SIZE) {
        printf("Name must be between 2 and 31 characters.\n");
        return EXIT_FAILURE;
    }

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("ERROR: Socket creation failed");
        return EXIT_FAILURE;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("ERROR: Invalid address");
        return EXIT_FAILURE;
    }

    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR: Connection failed");
        return EXIT_FAILURE;
    }

    send(socket_fd, name, NAME_SIZE, 0);

    printf("Connected to server. Type 'exit' to leave.\n");

    pthread_t send_thread;
    pthread_t receive_thread;

    pthread_create(&send_thread, NULL, &send_message_handler, NULL);
    pthread_create(&receive_thread, NULL, &receive_message_handler, NULL);

    pthread_join(send_thread, NULL);
    pthread_join(receive_thread, NULL);

    close(socket_fd);
    return 0;
}
