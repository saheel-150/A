#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <fcntl.h>
#include <io.h>

#define PORT 3000  // Port number for the server

// Function to send the contents of a file to the client
void serve_file(SOCKET client_socket, const char *filename) {
    char buffer[4096];
    FILE *file = fopen(filename, "rb"); // Open file in binary read mode
    if (file == NULL) {
        const char *response = "HTTP/1.1 404 Not Found\r\n"
                               "Content-Type: text/plain\r\n"
                               "Connection: close\r\n\r\n"
                               "File not found!";
        send(client_socket, response, strlen(response), 0);
        return;
    }

    // Send HTTP response headers
    const char *response_headers = "HTTP/1.1 200 OK\r\n"
                                   "Content-Type: text/html\r\n"
                                   "Connection: close\r\n\r\n";
    send(client_socket, response_headers, strlen(response_headers), 0);

    // Send the file content
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        send(client_socket, buffer, bytes_read, 0);
    }

    fclose(file);
}

// Function to execute the command and send the output to the client
void execute_command(SOCKET client_socket, const char *command) {
    char buffer[128];
    char output[4096];
    FILE *fp;

    // Execute the command
    fp = _popen(command, "r"); // Use _popen for Windows
    if (fp == NULL) {
        const char *response = "HTTP/1.1 500 Internal Server Error\r\n"
                               "Content-Type: text/plain\r\n"
                               "Connection: close\r\n\r\n"
                               "Failed to run command.";
        send(client_socket, response, strlen(response), 0);
        return;
    }

    // Prepare HTTP response
    strcpy(output, "HTTP/1.1 200 OK\r\n"
                   "Content-Type: text/plain\r\n"
                   "Connection: close\r\n\r\n");

    // Read command output and append it to the response
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strcat(output, buffer);
    }

    _pclose(fp); // Use _pclose for Windows
    send(client_socket, output, strlen(output), 0);
}

// Function to handle incoming requests
void handle_request(SOCKET client_socket) {
    char buffer[1024];
    int bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0); // Use recv instead of read

    if (bytes_read == SOCKET_ERROR) { // Check for SOCKET_ERROR
        printf("Receive failed. Error Code: %d\n", WSAGetLastError());
        closesocket(client_socket); // Use closesocket instead of close
        return;
    }

    buffer[bytes_read] = '\0';  // Null-terminate the buffer

    // Check if the request is for the favicon
    if (strstr(buffer, "GET /favicon.ico") != NULL) {
        const char *response = "HTTP/1.1 204 No Content\r\n"
                               "Connection: close\r\n\r\n";
        send(client_socket, response, strlen(response), 0);
        closesocket(client_socket); // Use closesocket instead of close
        return;
    }

    // Check if the request is for command execution
    char *command_start = strstr(buffer, "GET /execute?command=");
    if (command_start) {
        command_start += strlen("GET /execute?command=");
        char *command_end = strstr(command_start, " HTTP/");
        if (command_end) {
            *command_end = '\0'; // Null-terminate the command string
            execute_command(client_socket, command_start); // Execute the command
        }
    } else {
        // Serve the HTML page
        serve_file(client_socket, "index.html");
    }
}

// Main function to start the server
int main() {
    WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr;

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Failed to initialize Winsock. Error Code: %d\n", WSAGetLastError());
        return 1;
    }

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == INVALID_SOCKET) { // Use INVALID_SOCKET
        printf("Socket creation failed. Error Code: %d\n", WSAGetLastError());
        WSACleanup(); // Clean up Winsock
        return 1;
    }

    // Bind socket to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Bind failed. Error Code: %d\n", WSAGetLastError());
        closesocket(server_socket); // Use closesocket instead of close
        WSACleanup();
        return 1;
    }

    // Start listening for connections
    if (listen(server_socket, 5) == SOCKET_ERROR) {
        printf("Listen failed. Error Code: %d\n", WSAGetLastError());
        closesocket(server_socket); // Use closesocket instead of close
        WSACleanup();
        return 1;
    }
    printf("Server is listening on port %d\n", PORT);

    while (1) {
        client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == INVALID_SOCKET) { // Check for INVALID_SOCKET
            printf("Accept failed. Error Code: %d\n", WSAGetLastError());
            continue; // Skip to the next iteration
        }

        // Handle the request
        handle_request(client_socket);
        closesocket(client_socket); // Use closesocket instead of close
    }

    closesocket(server_socket);
    WSACleanup(); // Clean up Winsock
    return 0;
}