#!/bin/bash

# Socket Programming C - Build Script for Ubuntu/Linux
echo "================================================"
echo "   Socket Programming C - Ubuntu Build Script"
echo "================================================"
echo

# Check if gcc is available
if ! command -v gcc &> /dev/null; then
    echo "ERROR: GCC compiler not found!"
    echo "Please install build-essential package:"
    echo "sudo apt update"
    echo "sudo apt install build-essential"
    exit 1
fi

echo "GCC compiler found. Proceeding with compilation..."
echo

# Compile server
echo "[1/2] Compiling server.c..."
gcc -Wall -Wextra -std=c99 -o server server.c
if [ $? -ne 0 ]; then
    echo "ERROR: Failed to compile server.c"
    exit 1
fi
echo "✓ Server compiled successfully"

# Compile client
echo "[2/2] Compiling client.c..."
gcc -Wall -Wextra -std=c99 -o client client.c
if [ $? -ne 0 ]; then
    echo "ERROR: Failed to compile client.c"
    exit 1
fi
echo "✓ Client compiled successfully"

echo
echo "================================================"
echo "    Compilation Completed Successfully!"
echo "================================================"
echo
echo "Generated files:"
echo "  - server (TCP Server)"
echo "  - client (TCP Client)"
echo
echo "To run the programs:"
echo "  1. Open a terminal and run: ./server"
echo "  2. Open another terminal and run: ./client"
echo
echo "Making executables runnable..."
chmod +x server client
echo "✓ Execute permissions set"
echo
echo "Ready to run!"
