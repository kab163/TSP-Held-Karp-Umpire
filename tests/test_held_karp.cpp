#include "tsp/City.hpp"
#include "tsp/DistanceMatrix.hpp"
#include "tsp/HeldKarpSolver.hpp"
#include "tsp/UmpireAllocators.hpp"
#include <iostream>
#include <cmath>
#include <cassert>

using namespace tsp;

void test_single_city() {
    std::cout << "Testing single city (trivial case)..." << std::endl;

    std::vector<City> cities = {
        City(0, 0.0, 0.0, "Only")
    };

    DistanceMatrix dm(cities);
    HeldKarpSolver solver(dm);
    Tour tour = solver.solve();

    // Tour should be [0, 0] with length 0
    assert(tour.getLength() == 0.0);
    assert(tour.getCities().size() == 2);
    assert(tour.getCities()[0] == 0);
    assert(tour.getCities()[1] == 0);

    std::cout << "  PASSED: Single city" << std::endl;
}

void test_four_city_square() {
    std::cout << "Testing 4-city square (known optimal)..." << std::endl;

    // Create a unit square: (0,0), (1,0), (1,1), (0,1)
    std::vector<City> cities = {
        City(0, 0.0, 0.0, "A"),
        City(1, 1.0, 0.0, "B"),
        City(2, 1.0, 1.0, "C"),
        City(3, 0.0, 1.0, "D")
    };

    DistanceMatrix dm(cities);
    HeldKarpSolver solver(dm);
    Tour tour = solver.solve();

    // Optimal tour around the square should be length 4.0
    std::cout << "  Tour length: " << tour.getLength() << std::endl;
    assert(std::abs(tour.getLength() - 4.0) < 1e-6);
    assert(tour.isValid(4));

    std::cout << "  PASSED: 4-city square" << std::endl;
}

void test_three_city_triangle() {
    std::cout << "Testing 3-city triangle..." << std::endl;

    // Create an equilateral triangle
    std::vector<City> cities = {
        City(0, 0.0, 0.0, "A"),
        City(1, 1.0, 0.0, "B"),
        City(2, 0.5, std::sqrt(3.0)/2.0, "C")
    };

    DistanceMatrix dm(cities);
    HeldKarpSolver solver(dm);
    Tour tour = solver.solve();

    // Optimal tour is perimeter of equilateral triangle with side 1.0
    // Should be approximately 3.0
    std::cout << "  Tour length: " << tour.getLength() << std::endl;
    assert(std::abs(tour.getLength() - 3.0) < 1e-4);
    assert(tour.isValid(3));

    std::cout << "  PASSED: 3-city triangle" << std::endl;
}

void test_tour_validity() {
    std::cout << "Testing tour validity checks..." << std::endl;

    std::vector<City> cities = {
        City(0, 0.0, 0.0),
        City(1, 1.0, 1.0),
        City(2, 2.0, 2.0)
    };

    DistanceMatrix dm(cities);
    HeldKarpSolver solver(dm);
    Tour tour = solver.solve();

    assert(tour.isValid(3));
    assert(tour.getCities().front() == 0);
    assert(tour.getCities().back() == 0);

    std::cout << "  PASSED: Tour validity" << std::endl;
}

int main() {
    std::cout << "=== Held-Karp Algorithm Tests ===" << std::endl;

    try {
        UmpireAllocators::initialize();

        test_single_city();
        test_three_city_triangle();
        test_four_city_square();
        test_tour_validity();

        UmpireAllocators::cleanup();

        std::cout << "\nAll tests PASSED!" << std::endl;
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test FAILED: " << e.what() << std::endl;
        return 1;
    }
}
