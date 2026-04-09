#include "tsp/City.hpp"
#include "tsp/DistanceMatrix.hpp"
#include "tsp/UmpireAllocators.hpp"
#include <iostream>
#include <cmath>
#include <cassert>

using namespace tsp;

void test_euclidean_distance() {
    std::cout << "Testing Euclidean distance calculation..." << std::endl;

    City c1(0, 0.0, 0.0, "Origin");
    City c2(1, 3.0, 4.0, "Point");

    double dist = c1.distanceTo(c2);
    assert(std::abs(dist - 5.0) < 1e-6);

    std::cout << "  PASSED: Euclidean distance" << std::endl;
}

void test_distance_matrix_symmetry() {
    std::cout << "Testing distance matrix symmetry..." << std::endl;

    std::vector<City> cities = {
        City(0, 0.0, 0.0, "A"),
        City(1, 1.0, 0.0, "B"),
        City(2, 1.0, 1.0, "C")
    };

    DistanceMatrix dm(cities);

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            assert(std::abs(dm.getDistance(i, j) - dm.getDistance(j, i)) < 1e-6);
        }
    }

    std::cout << "  PASSED: Distance matrix symmetry" << std::endl;
}

void test_distance_matrix_diagonal() {
    std::cout << "Testing distance matrix diagonal..." << std::endl;

    std::vector<City> cities = {
        City(0, 0.0, 0.0, "A"),
        City(1, 5.0, 5.0, "B")
    };

    DistanceMatrix dm(cities);

    assert(std::abs(dm.getDistance(0, 0)) < 1e-6);
    assert(std::abs(dm.getDistance(1, 1)) < 1e-6);

    std::cout << "  PASSED: Distance matrix diagonal" << std::endl;
}

int main() {
    std::cout << "=== Distance Matrix Tests ===" << std::endl;

    try {
        UmpireAllocators::initialize();

        test_euclidean_distance();
        test_distance_matrix_symmetry();
        test_distance_matrix_diagonal();

        UmpireAllocators::cleanup();

        std::cout << "\nAll tests PASSED!" << std::endl;
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test FAILED: " << e.what() << std::endl;
        return 1;
    }
}
