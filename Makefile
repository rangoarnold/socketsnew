# Makefile for Socket Programming in C
# Works on both Windows (with MinGW) and Linux/Unix systems

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Windows specific settings
ifeq ($(OS),Windows_NT)
    LDFLAGS = -lws2_32
    EXE_EXT = .exe
    RM = del /Q
else
    LDFLAGS = 
    EXE_EXT = 
    RM = rm -f
endif

# Target executables
SERVER = server$(EXE_EXT)
CLIENT = client$(EXE_EXT)

# Source files
SERVER_SRC = server.c
CLIENT_SRC = client.c

# Default target
all: $(SERVER) $(CLIENT)
	@echo "✓ All programs compiled successfully!"
	@echo "Usage:"
	@echo "  1. Run server: ./$(SERVER)"
	@echo "  2. Run client: ./$(CLIENT)"

# Compile server
$(SERVER): $(SERVER_SRC)
	@echo "Compiling server..."
	$(CC) $(CFLAGS) -o $(SERVER) $(SERVER_SRC) $(LDFLAGS)
	@echo "✓ Server compiled successfully"

# Compile client
$(CLIENT): $(CLIENT_SRC)
	@echo "Compiling client..."
	$(CC) $(CFLAGS) -o $(CLIENT) $(CLIENT_SRC) $(LDFLAGS)
	@echo "✓ Client compiled successfully"

# Clean compiled files
clean:
	@echo "Cleaning compiled files..."
	$(RM) $(SERVER) $(CLIENT)
	@echo "✓ Clean completed"

# Run server
run-server: $(SERVER)
	@echo "Starting server..."
	./$(SERVER)

# Run client
run-client: $(CLIENT)
	@echo "Starting client..."
	./$(CLIENT)

# Help target
help:
	@echo "Socket Programming Makefile"
	@echo "Available targets:"
	@echo "  all         - Compile both server and client"
	@echo "  server      - Compile only server"
	@echo "  client      - Compile only client"
	@echo "  clean       - Remove compiled executables"
	@echo "  run-server  - Compile and run server"
	@echo "  run-client  - Compile and run client"
	@echo "  help        - Show this help message"

# Declare phony targets
.PHONY: all clean run-server run-client help
