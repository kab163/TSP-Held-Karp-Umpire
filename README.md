# TSP Mini App with Held-Karp Algorithm and Umpire

A C++ mini application that solves the Traveling Salesman Problem (TSP) using the Held-Karp dynamic programming algorithm, with memory management handled by Umpire.

## Overview

This project demonstrates:
- **Held-Karp Algorithm**: Optimal TSP solution using dynamic programming with O(n² × 2ⁿ) time and O(n × 2ⁿ) space complexity
- **Umpire Memory Management**: All major memory allocations (distance matrix, DP table, tour data) managed through Umpire allocators
- **Pool Allocators**: Uses QuickPool for uniform DP table allocations and DynamicPool for variable-size tour data
- **Modern C++**: C++14 with CMake build system and comprehensive testing

## Project Structure

```
MiniApp/
├── CMakeLists.txt          # Root build configuration
├── include/tsp/            # Public headers
│   ├── City.hpp           # City data structure
│   ├── DistanceMatrix.hpp # Precomputed distance matrix
│   ├── Tour.hpp           # Tour representation
│   ├── TSPSolver.hpp      # Abstract solver interface
│   ├── HeldKarpSolver.hpp # Held-Karp implementation
│   └── UmpireAllocators.hpp # Umpire utilities
├── src/                    # Implementation files
├── apps/                   # Main application
├── tests/                  # Unit tests
├── data/                   # Sample city data
├── scripts/                # Build and utility scripts
└── tpl/umpire/            # Umpire submodule (v2025.12.0)
```

## Requirements

- C++14 compatible compiler (GCC 7+, Clang 5+, or MSVC 2017+)
- CMake 3.14 or higher
- Git (for submodules)

## Building

### Quick Start

```bash
# Clone the repository
git clone <your-repo-url> MiniApp
cd MiniApp

# Initialize Umpire submodule
git submodule update --init --recursive

# Build using the provided script
./scripts/build.sh

# Or manually:
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j
```

### Build Options

- `USE_UMPIRE=ON/OFF`: Enable/disable Umpire memory management (default: ON)
- `CMAKE_BUILD_TYPE`: Debug or Release (default: Release)

Example:
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug -DUSE_UMPIRE=OFF
```

## Usage

### Main Application

```bash
# Generate and solve 5 random cities
./build/tsp_solver -n 5

# Load cities from file
./build/tsp_solver -f data/cities_8.txt

# Help
./build/tsp_solver --help
```

### City File Format

Each line: `id x y [name]`

Example:
```
0 10.50 20.30 CityA
1 15.20 25.80 CityB
2 30.10 40.50 CityC
```

### Generate Test Data

```bash
# Generate 10 random cities
python3 scripts/generate_cities.py 10 data/cities_10.txt

# Print to stdout
python3 scripts/generate_cities.py 5
```

## Running Tests

```bash
# Run all tests
./scripts/run_tests.sh

# Or manually
cd build
ctest --output-on-failure

# Run individual tests
./build/test_distance_matrix
./build/test_umpire_integration
./build/test_held_karp
```

## Algorithm Details

### Held-Karp Dynamic Programming

The algorithm uses:
- **Bitmask representation** for city subsets (efficient, cache-friendly)
- **Flat 2D DP table**: `dp[mask][city]` stored as `dp[mask * n + city]`
- **Parent tracking** for tour reconstruction via backtracking
- **Recurrence relation**: `dp[S ∪ {k}][k] = min(dp[S][j] + dist[j][k])` for all j in S

### Memory Management with Umpire

Three specialized allocators:

1. **HOST**: Default host memory for distance matrix
2. **DP_POOL**: QuickPool (100MB initial) for DP table - large uniform allocations
3. **TOUR_POOL**: DynamicPool (1MB initial) for tour data - variable sizes

Memory statistics are printed after solving to show allocator usage.

## Performance Expectations

| Cities | Time (approx) | Memory (approx) | Notes |
|--------|---------------|-----------------|-------|
| 4      | <1ms          | ~500 bytes      | Good for testing |
| 8      | ~10ms         | ~8 KB           | Reasonable |
| 12     | ~100ms        | ~192 KB         | Practical limit for quick runs |
| 16     | ~2s           | ~4 MB           | Noticeable delay |
| 20     | ~60s          | ~80 MB          | Practical limit |
| 24     | ~15min        | ~1.3 GB         | Memory-intensive (not recommended) |

Note: Times are approximate and depend on hardware. The algorithm warns for n > 20 and rejects n > 24.

## Example Output

```
=== TSP Solver with Held-Karp Algorithm ===
Initializing Umpire memory management...
Created DP_POOL allocator (100MB initial, 10MB coalesce)
Created TOUR_POOL allocator (1MB initial, 100KB coalesce)

Generating 5 random cities
Number of cities: 5

Cities:
  City 0: (20.27, 73.28) - City0
  City 1: (47.68, 44.52) - City1
  City 2: (85.07, 37.82) - City2
  City 3: (38.40, 49.04) - City3
  City 4: (10.59, 28.18) - City4

Computing distance matrix...

Solving TSP with Held-Karp algorithm for 5 cities...
Allocated DP table: 0.00 MB for dp, 0.00 MB for parent
Solution found with length: 195.82

=== Solution ===
Optimal tour length: 195.82
Computation time: 2 ms
Tour: 0 4 1 2 3 0
Tour validation: PASSED

HOST allocator:
  Current size: 800 bytes
  High watermark: 800 bytes
DP_POOL allocator:
  Current size: 0 bytes
  High watermark: 640 bytes
TOUR_POOL allocator:
  Current size: 0 bytes
  High watermark: 0 bytes
```

## Testing Strategy

- **test_distance_matrix**: Euclidean distance calculation, symmetry, diagonal
- **test_umpire_integration**: Allocator initialization, allocation/deallocation cycles, statistics
- **test_held_karp**: Small known solutions (square, triangle), tour validity

All tests use Umpire allocators when enabled.

## GitHub Repository Setup

To push to GitHub:

```bash
# Create GitHub repo (via CLI or web)
gh repo create TSPMiniApp --public

# Add remote and push
git remote add origin <your-repo-url>
git add .
git commit -m "Initial commit: TSP with Held-Karp and Umpire"
git push -u origin main
```

Note: The `.gitmodules` file is already configured with Umpire as a submodule at v2025.12.0.

## Implementation Notes

### Why Held-Karp?
- Guarantees optimal solution (not a heuristic)
- Clean DP structure ideal for demonstrating memory management
- Significant memory requirements (O(n × 2ⁿ)) showcase Umpire's capabilities

### Why Umpire?
- Pool allocators reduce allocation overhead for uniform DP table
- Memory tracking provides insights into algorithm behavior
- Prepares codebase for future extensions (GPU, HBM, distributed memory)

### Key Design Decisions
- **Bitmask representation**: Compact, fast bit operations, natural array indexing
- **Flat array layout**: Better cache locality than 2D pointer arrays
- **Conditional compilation**: `USE_UMPIRE` flag allows building without Umpire

## Troubleshooting

### Long Build Times
The first build can take several minutes due to Umpire compilation. The CMakeLists.txt disables Umpire's tests and examples to speed this up. Consider using `ccache` for faster rebuilds.

### Memory Errors
If you encounter out-of-memory errors:
- Reduce the number of cities (try n ≤ 16)
- Increase system swap space
- The application automatically rejects n > 24

### Submodule Issues
If Umpire submodule is missing:
```bash
git submodule update --init --recursive
```

## License

This project uses Umpire which is released under an MIT license. See `tpl/umpire/LICENSE` for details.

## References

- Held-Karp Algorithm: Held, M., & Karp, R. M. (1962). "A dynamic programming approach to sequencing problems"
- Umpire Documentation: https://umpire.readthedocs.io/
- Umpire GitHub: https://github.com/LLNL/Umpire
