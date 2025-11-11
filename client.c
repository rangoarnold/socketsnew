

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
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

#define SERVER_IP "127.0.0.1"  
#define PORT 8080
#define BUFFER_SIZE 1024

// Function to initialize Winsock on Windows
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

// Function to cleanup Winsock on Windows
void cleanup_winsock() {
#ifdef _WIN32
    WSACleanup();
#endif
}

// Function to send message to server
int send_message(SOCKET socket, const char* message) {
    int bytes_sent = send(socket, message, strlen(message), 0);
    if (bytes_sent == SOCKET_ERROR) {
        printf("Failed to send message to server\n");
        return -1;
    }
    printf("Sent to server: %s", message);
    return bytes_sent;
}

// Function to receive message from server
int receive_message(SOCKET socket, char* buffer, int buffer_size) {
    memset(buffer, 0, buffer_size);
    int bytes_received = recv(socket, buffer, buffer_size - 1, 0);
    
    if (bytes_received <= 0) {
        if (bytes_received == 0) {
            printf("Server closed the connection\n");
        } else {
            printf("Failed to receive data from server\n");
        }
        return bytes_received;
    }
    
    buffer[bytes_received] = '\0';  // Null-terminate
    printf("Received from server: %s", buffer);
    return bytes_received;
}

int main() {
    SOCKET client_socket;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];
    
    // Initialize Winsock (Windows only)
    if (init_winsock() != 0) {
        return 1;
    }
    
    printf("=== TCP Client Starting ===\n");
    
    // Step 1: Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == INVALID_SOCKET) {
        printf("Failed to create socket\n");
        cleanup_winsock();
        return 1;
    }
    printf("✓ Socket created successfully\n");
    
    // Step 2: Setup server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IP address from string to binary form
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        printf("Invalid server IP address: %s\n", SERVER_IP);
        closesocket(client_socket);
        cleanup_winsock();
        return 1;
    }
    
    // Step 3: Connect to server
    printf("Connecting to server %s:%d...\n", SERVER_IP, PORT);
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Failed to connect to server\n");
        printf("Make sure the server is running on %s:%d\n", SERVER_IP, PORT);
        closesocket(client_socket);
        cleanup_winsock();
        return 1;
    }
    printf("✓ Connected to server successfully!\n\n");
    
    // Step 4: Receive welcome message from server
    if (receive_message(client_socket, buffer, BUFFER_SIZE) <= 0) {
        closesocket(client_socket);
        cleanup_winsock();
        return 1;
    }
    
    printf("\n=== Communication Started ===\n");
    printf("Type messages to send to server (type 'quit' to exit):\n");
    
    // Step 5: Send and receive messages
    while (1) {
        printf("\nEnter message: ");
        fflush(stdout);
        
        // Get user input
        if (fgets(message, BUFFER_SIZE, stdin) == NULL) {
            printf("Error reading input\n");
            break;
        }
        
        // Send message to server
        if (send_message(client_socket, message) <= 0) {
            break;
        }
        
        // Check if user wants to quit
        if (strncmp(message, "quit", 4) == 0) {
            printf("Closing connection...\n");
            break;
        }
        
        // Receive response from server
        if (receive_message(client_socket, buffer, BUFFER_SIZE) <= 0) {
            break;
        }
    }
    
    // Step 6: Close socket and cleanup
    printf("\n=== Closing Connection ===\n");
    closesocket(client_socket);
    cleanup_winsock();
    printf("✓ Socket closed successfully\n");
    printf("Client terminated.\n");
    
    return 0;
}
