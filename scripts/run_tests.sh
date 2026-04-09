#!/bin/bash
set -e

if [ ! -d "build" ]; then
    echo "Error: build directory not found. Run build.sh first."
    exit 1
fi

cd build

echo "=== Running Tests ==="
echo ""

ctest --output-on-failure

echo ""
echo "=== All Tests Complete ==="
