#!/bin/bash
set -e
echo "=== Building Dijkstra Visualizer ==="
mkdir -p build && cd build
cmake ../.. && make -j$(nproc)
echo "=== Build completed ==="
