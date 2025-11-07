#!/bin/bash

# This script runs an example C++ program through the compiler.

# Compile the example C++ program
./build.sh

# Run the compiler on the example program
./src/main < examples/hello.cpp > output.txt

# Check if the compilation was successful
if [ $? -eq 0 ]; then
    echo "Compilation successful. Executable generated."
    # Run the generated executable
    ./output
else
    echo "Compilation failed. Check output.txt for errors."
fi