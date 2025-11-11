
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #define SOCKET int
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
    #define closesocket close
#endif

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 5

int init_winsock() {
#ifdef _WIN32
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        printf("WSAStartup failed: %d\n", result);
        return -1;
    }
#endif
    return 0;
}

void cleanup_winsock() {
#ifdef _WIN32
    WSACleanup();
#endif
}

void handle_client(SOCKET client_socket, struct sockaddr_in client_addr) {
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    int bytes_received;
    
    printf("Client connected from %s:%d\n", 
           inet_ntoa(client_addr.sin_addr), 
           ntohs(client_addr.sin_port));
    
    
    const char* welcome_msg = "Welcome to the TCP Server! Type 'quit' to exit.\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);
    
    while (1) {

        memset(buffer, 0, BUFFER_SIZE);
        
        // Receive data from client
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            printf("Client disconnected or error occurred\n");
            break;
        }
        
        buffer[bytes_received] = '\0';
        
        if (buffer[strlen(buffer) - 1] == '\n') {
            buffer[strlen(buffer) - 1] = '\0';
        }
        
        printf("Received from client: %s\n", buffer);
        
        // Check if client wants to quit
        if (strcmp(buffer, "quit") == 0) {
            printf("Client requested to quit\n");
            break;
        }
        
        snprintf(response, BUFFER_SIZE, "Server Echo: %s\n", buffer);
        
        // Send response to client
        int bytes_sent = send(client_socket, response, strlen(response), 0);
        if (bytes_sent == SOCKET_ERROR) {
            printf("Failed to send response to client\n");
            break;
        }
        
        printf("Sent response: %s", response);
    }
    
    printf("Closing connection with client\n");
}

int main() {
    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    if (init_winsock() != 0) {
        return 1;
    }
    
    printf("=== TCP Server Starting ===\n");
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == INVALID_SOCKET) {
        printf("Failed to create socket\n");
        cleanup_winsock();
        return 1;
    }
    printf("✓ Socket created successfully\n");
    
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, 
                   (char*)&opt, sizeof(opt)) < 0) {
        printf("Warning: Failed to set SO_REUSEADDR\n");
    }
    
    // Step 2: Setup server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT);       // Convert port to network byte order
    
    // Step 3: Bind socket to address and port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Failed to bind socket to port %d\n", PORT);
        closesocket(server_socket);
        cleanup_winsock();
        return 1;
    }
    printf("Socket bound to port %d\n", PORT);
    
    // Step 4: Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == SOCKET_ERROR) {
        printf("Failed to listen on socket\n");
        closesocket(server_socket);
        cleanup_winsock();
        return 1;
    }
    printf("Server listening on port %d (max %d clients)\n", PORT, MAX_CLIENTS);
    printf("Waiting for client connections...\n\n");
    
    // Step 5: Accept and handle client connections
    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        
        if (client_socket == INVALID_SOCKET) {
            printf("Failed to accept client connection\n");
            continue;
        }
        
        // Handle client communication
        handle_client(client_socket, client_addr);
        
        // Step 6: Close client connection
        closesocket(client_socket);
        printf("Client connection closed\n\n");
        printf("Waiting for next client...\n");
    }
    
    // Cleanup (this code won't be reached in the current implementation)
    closesocket(server_socket);
    cleanup_winsock();
    
    return 0;
}
