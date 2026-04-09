#!/bin/bash
set -e

echo "=== Building TSP Mini App ==="

# Initialize Umpire submodule if needed
if [ ! -f "tpl/umpire/CMakeLists.txt" ]; then
    echo "Initializing Umpire submodule..."
    git submodule update --init --recursive
fi

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo "Building..."
make -j$(sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || echo 4)

echo ""
echo "=== Build Complete ==="
echo "Executables:"
echo "  - tsp_solver (main application)"
echo "  - test_distance_matrix"
echo "  - test_umpire_integration"
echo "  - test_held_karp"
echo ""
echo "Run tests with: ctest --output-on-failure"
echo "Or use: ../scripts/run_tests.sh"
