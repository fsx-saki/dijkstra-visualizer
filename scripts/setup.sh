#!/bin/bash
set -e
echo "=== Dijkstra Visualizer - Setup Script ==="

if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    if command -v apt-get &> /dev/null; then
        sudo apt-get update
        sudo apt-get install -y build-essential cmake libsfml-dev
    elif command -v dnf &> /dev/null; then
        sudo dnf install -y gcc-c++ cmake SFML-devel
    fi
elif [[ "$OSTYPE" == "darwin"* ]]; then
    if command -v brew &> /dev/null; then
        brew install cmake sfml
    fi
fi
echo "=== Setup completed ==="
