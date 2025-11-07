#!/bin/bash

# Build script for the small C++ compiler project

# Set the build directory
BUILD_DIR=build

# Create the build directory if it doesn't exist
if [ ! -d "$BUILD_DIR" ]; then
    mkdir "$BUILD_DIR"
fi

# Navigate to the build directory
cd "$BUILD_DIR"

# Run CMake to configure the project
cmake ..

# Compile the project
make

# Check if the build was successful
if [ $? -eq 0 ]; then
    echo "Build successful!"
else
    echo "Build failed!"
    exit 1
fi

# Optionally, you can run tests or other commands here
# ./run_tests.sh  # Uncomment to run tests after building

# End of script