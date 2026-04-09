#!/usr/bin/env python3
"""
Generate random city data for TSP testing.
Usage: python3 generate_cities.py <num_cities> [output_file]
"""

import sys
import random

def generate_cities(n, output_file=None):
    """Generate n random cities with coordinates in [0, 100] x [0, 100]"""
    lines = []
    for i in range(n):
        x = random.uniform(0, 100)
        y = random.uniform(0, 100)
        line = f"{i} {x:.2f} {y:.2f} City{i}\n"
        lines.append(line)

    if output_file:
        with open(output_file, 'w') as f:
            f.writelines(lines)
        print(f"Generated {n} cities in {output_file}")
    else:
        for line in lines:
            print(line, end='')

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python3 generate_cities.py <num_cities> [output_file]")
        sys.exit(1)

    n = int(sys.argv[1])
    output_file = sys.argv[2] if len(sys.argv) > 2 else None

    random.seed(42)  # For reproducible results
    generate_cities(n, output_file)
