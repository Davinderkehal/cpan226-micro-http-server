/*
Project Title: Micro HTTP/1.1 Server
Course: CPAN226 Network Programming
Project: Project 10
Student Name: Davinder Kehal ( ID# N01718686 )

Description:
This project is a lightweight HTTP/1.1 web server built in C using Winsock.
It manually accepts client connections, parses GET requests, serves static files,
and returns a custom 404 page for invalid routes.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 4096

void send_file(SOCKET client_fd, const char *file_path, const char *content_type, const char *status) {
    FILE *file = fopen(file_path, "rb");

    if (file == NULL) {
        const char *not_found =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 13\r\n"
            "\r\n"
            "404 Not Found";
        send(client_fd, not_found, (int)strlen(not_found), 0);
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char *file_data = (char *)malloc(file_size);
    if (file_data == NULL) {
        fclose(file);
        return;
    }

    fread(file_data, 1, file_size, file);
    fclose(file);

    char header[256];
    snprintf(header, sizeof(header),
        "HTTP/1.1 %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %ld\r\n"
        "\r\n",
        status, content_type, file_size);

    send(client_fd, header, (int)strlen(header), 0);
    send(client_fd, file_data, (int)file_size, 0);

    free(file_data);
}

int main() {
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int client_len = sizeof(client_addr);

    char buffer[BUFFER_SIZE];
    char method[16];
    char path[256];

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed.\n");
        return 1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        printf("Socket creation failed.\n");
        WSACleanup();
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Bind failed.\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    if (listen(server_fd, 5) == SOCKET_ERROR) {
        printf("Listen failed.\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Server is running at http://localhost:%d\n", PORT);
    printf("Waiting for connections...\n\n");

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd == INVALID_SOCKET) {
            printf("Accept failed.\n");
            continue;
        }

        printf("Client connected.\n");

        int bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received > 0) {
            buffer[bytes_received] = '\0';

            printf("Request received:\n%s\n", buffer);

            sscanf(buffer, "%15s %255s", method, path);

            printf("Method: %s\n", method);
            printf("Path: %s\n", path);

            if (strcmp(method, "GET") != 0) {
                const char *bad_method =
                    "HTTP/1.1 405 Method Not Allowed\r\n"
                    "Content-Type: text/plain\r\n"
                    "Content-Length: 22\r\n"
                    "\r\n"
                    "405 Method Not Allowed";
                send(client_fd, bad_method, (int)strlen(bad_method), 0);
            } else if (strcmp(path, "/") == 0) {
                send_file(client_fd, "www/index.html", "text/html", "200 OK");
            } else if (strcmp(path, "/about.html") == 0) {
                send_file(client_fd, "www/about.html", "text/html", "200 OK");
            } else if (strcmp(path, "/style.css") == 0) {
                send_file(client_fd, "www/style.css", "text/css", "200 OK");
            } else {
                send_file(client_fd, "www/404.html", "text/html", "404 Not Found");
            }
        }

        closesocket(client_fd);
        printf("Connection closed.\n\n");
    }

    closesocket(server_fd);
    WSACleanup();

    return 0;
}