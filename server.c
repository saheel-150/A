#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 3000  // Port number for the server

// Function to send the contents of a file to the client
void serve_file(int client_socket, const char *filename) {
    char buffer[4096];
    int file = open(filename, O_RDONLY); // Open file in read-only mode
    if (file < 0) {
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
    int bytes_read;
    while ((bytes_read = read(file, buffer, sizeof(buffer))) > 0) {
        send(client_socket, buffer, bytes_read, 0);
    }

    close(file);
}

// Function to execute the command and send the output to the client
void execute_command(int client_socket, const char *command) {
    char buffer[128];
    char output[4096];
    FILE *fp;

    // Execute the command
    fp = popen(command, "r");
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

    pclose(fp);
    send(client_socket, output, strlen(output), 0);
}

// Function to handle incoming requests
void handle_request(int client_socket) {
    char buffer[1024];
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    
    if (bytes_read < 0) {
        perror("Read failed");
        close(client_socket);
        return;
    }

    buffer[bytes_read] = '\0';  // Null-terminate the buffer

    // Check if the request is for the favicon
    if (strstr(buffer, "GET /favicon.ico") != NULL) {
        const char *response = "HTTP/1.1 204 No Content\r\n"
                               "Connection: close\r\n\r\n";
        send(client_socket, response, strlen(response), 0);
        close(client_socket);
        return;
    }

    // Check if the request is for the command execution
    char *command_start = strstr(buffer, "GET /execute?command=");
    if (command_start) {
        command_start += strlen("GET /execute?command=");
        char *command_end = strstr(command_start, " HTTP/");
        if (command_end) {
            *command_end = '\0'; // Null-terminate the command string
            execute_command(client_socket, command_start);  // Execute the command
        }
    } else {
        // Serve the HTML page
        serve_file(client_socket, "index.html");
    }
}

// Main function to start the server
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind socket to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d\n", PORT);

    while (1) {
        client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;  // Skip to the next iteration
        }

        // Handle the request
        handle_request(client_socket);
        close(client_socket);  // Close the client socket after handling the request
    }

    close(server_socket);
    return 0;
}
