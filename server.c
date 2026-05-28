/*
 * Multi-Client Chat Application - Server
 * Language: C
 * Concepts: TCP/IP Socket Programming, pthread, arrays, structures, pointers
 *
 * Compile:
 *   gcc server.c -o server -pthread
 *
 * Run:
 *   ./server
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024
#define NAME_SIZE 32

typedef struct {
    struct sockaddr_in address;
    int socket_fd;
    int uid;
    char name[NAME_SIZE];
} Client;

Client *clients[MAX_CLIENTS];
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;
static unsigned int uid = 10;

void trim_newline(char *str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void add_client(Client *client) {
    pthread_mutex_lock(&clients_mutex);

    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] == NULL) {
            clients[i] = client;
            break;
        }
    }

    pthread_mutex_unlock(&clients_mutex);
}

void remove_client(int uid) {
    pthread_mutex_lock(&clients_mutex);

    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] != NULL && clients[i]->uid == uid) {
            clients[i] = NULL;
            break;
        }
    }

    pthread_mutex_unlock(&clients_mutex);
}

void send_message(char *message, int sender_uid) {
    pthread_mutex_lock(&clients_mutex);

    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] != NULL && clients[i]->uid != sender_uid) {
            if (write(clients[i]->socket_fd, message, strlen(message)) < 0) {
                perror("ERROR: write to socket failed");
            }
        }
    }

    pthread_mutex_unlock(&clients_mutex);
}

void *handle_client(void *arg) {
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE + NAME_SIZE];
    int leave_flag = 0;

    Client *client = (Client *)arg;

    if (recv(client->socket_fd, client->name, NAME_SIZE, 0) <= 0 || strlen(client->name) < 2) {
        printf("Client did not enter a valid name.\n");
        leave_flag = 1;
    } else {
        snprintf(message, sizeof(message), "%s joined the chat.\n", client->name);
        printf("%s", message);
        send_message(message, client->uid);
    }

    while (!leave_flag) {
        int receive = recv(client->socket_fd, buffer, BUFFER_SIZE, 0);

        if (receive > 0) {
            buffer[receive] = '\0';
            trim_newline(buffer);

            if (strlen(buffer) > 0) {
                snprintf(message, sizeof(message), "%s: %s\n", client->name, buffer);
                printf("%s", message);
                send_message(message, client->uid);
            }
        } else if (receive == 0 || strcmp(buffer, "exit") == 0) {
            snprintf(message, sizeof(message), "%s left the chat.\n", client->name);
            printf("%s", message);
            send_message(message, client->uid);
            leave_flag = 1;
        } else {
            perror("ERROR: recv failed");
            leave_flag = 1;
        }

        memset(buffer, 0, BUFFER_SIZE);
        memset(message, 0, sizeof(message));
    }

    close(client->socket_fd);
    remove_client(client->uid);
    free(client);
    pthread_detach(pthread_self());

    return NULL;
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    pthread_t thread_id;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("ERROR: Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int option = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option)) < 0) {
        perror("ERROR: setsockopt failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR: Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 10) < 0) {
        perror("ERROR: Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("=====================================\n");
    printf(" Multi-Client Chat Server Started\n");
    printf(" Listening on port %d\n", PORT);
    printf("=====================================\n");

    while (1) {
        socklen_t client_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);

        if (client_fd < 0) {
            perror("ERROR: Accept failed");
            continue;
        }

        if ((uid - 10) >= MAX_CLIENTS) {
            printf("Maximum clients connected. Connection rejected.\n");
            close(client_fd);
            continue;
        }

        Client *client = (Client *)malloc(sizeof(Client));
        client->address = client_addr;
        client->socket_fd = client_fd;
        client->uid = uid++;

        add_client(client);
        pthread_create(&thread_id, NULL, &handle_client, (void *)client);
    }

    close(server_fd);
    return 0;
}
