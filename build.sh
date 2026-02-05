#!/bin/bash

# Adaptive Execution Engine - Build Script for Unix/Linux/macOS

echo ""
echo "============================================="
echo " ADAPTIVE EXECUTION ENGINE - BUILD SCRIPT"
echo "============================================="
echo ""

# Remove existing build directory if it exists
if [ -d "build" ]; then
    echo "Removing existing build directory..."
    rm -rf build
fi

# Create build directory
echo "Creating build directory..."
mkdir build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake ..

if [ $? -ne 0 ]; then
    echo ""
    echo "ERROR: CMake configuration failed!"
    echo ""
    cd ..
    exit 1
fi

# Build
echo ""
echo "Building project..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

if [ $? -ne 0 ]; then
    echo ""
    echo "ERROR: Build failed!"
    echo ""
    cd ..
    exit 1
fi

# Success
echo ""
echo "============================================="
echo " BUILD SUCCESSFUL!"
echo "============================================="
echo ""
echo "To run the simulation:"
echo "  cd build"
echo "  ./adaptive_exec_engine"
echo ""

cd ..
