#include "tsp/City.hpp"
#include "tsp/DistanceMatrix.hpp"
#include "tsp/HeldKarpSolver.hpp"
#include "tsp/UmpireAllocators.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <chrono>

using namespace tsp;

std::vector<City> loadCitiesFromFile(const std::string& filename) {
    std::vector<City> cities;
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int id;
        double x, y;
        std::string name;

        if (iss >> id >> x >> y) {
            // Read the rest of the line as the city name (optional)
            std::getline(iss, name);
            if (!name.empty() && name[0] == ' ') {
                name = name.substr(1);  // Remove leading space
            }
            cities.emplace_back(id, x, y, name);
        }
    }

    file.close();
    return cities;
}

std::vector<City> generateRandomCities(int n) {
    std::vector<City> cities;
    for (int i = 0; i < n; ++i) {
        double x = (rand() % 1000) / 10.0;
        double y = (rand() % 1000) / 10.0;
        cities.emplace_back(i, x, y, "City" + std::to_string(i));
    }
    return cities;
}

void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " [options]" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -f <file>    Load cities from file" << std::endl;
    std::cout << "  -n <number>  Generate N random cities (default: 5)" << std::endl;
    std::cout << "  -h, --help   Show this help message" << std::endl;
    std::cout << std::endl;
    std::cout << "File format: Each line should contain: id x y [name]" << std::endl;
}

int main(int argc, char** argv) {
    // Parse command line arguments
    std::string filename;
    int numCities = 5;
    bool useFile = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-f" && i + 1 < argc) {
            filename = argv[++i];
            useFile = true;
        } else if (arg == "-n" && i + 1 < argc) {
            numCities = std::atoi(argv[++i]);
            useFile = false;
        } else if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown argument: " << arg << std::endl;
            printUsage(argv[0]);
            return 1;
        }
    }

    try {
        // Initialize Umpire allocators
        std::cout << "=== TSP Solver with Held-Karp Algorithm ===" << std::endl;
        std::cout << "Initializing Umpire memory management..." << std::endl;
        UmpireAllocators::initialize();
        std::cout << std::endl;

        // Load or generate cities
        std::vector<City> cities;
        if (useFile) {
            std::cout << "Loading cities from file: " << filename << std::endl;
            cities = loadCitiesFromFile(filename);
        } else {
            std::cout << "Generating " << numCities << " random cities" << std::endl;
            cities = generateRandomCities(numCities);
        }

        std::cout << "Number of cities: " << cities.size() << std::endl;
        std::cout << std::endl;

        // Display cities
        std::cout << "Cities:" << std::endl;
        for (const auto& city : cities) {
            std::cout << "  City " << city.id << ": (" << city.x << ", " << city.y << ")";
            if (!city.name.empty()) {
                std::cout << " - " << city.name;
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;

        // Create distance matrix
        std::cout << "Computing distance matrix..." << std::endl;
        DistanceMatrix distMatrix(cities);
        std::cout << std::endl;

        // Solve TSP
        auto startTime = std::chrono::high_resolution_clock::now();

        HeldKarpSolver solver(distMatrix);
        Tour tour = solver.solve();

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        std::cout << std::endl;

        // Display results
        std::cout << "=== Solution ===" << std::endl;
        std::cout << "Optimal tour length: " << tour.getLength() << std::endl;
        std::cout << "Computation time: " << duration.count() << " ms" << std::endl;
        std::cout << "Tour: ";
        for (int cityId : tour.getCities()) {
            std::cout << cityId << " ";
        }
        std::cout << std::endl;
        std::cout << std::endl;

        // Validate tour
        if (tour.isValid(cities.size())) {
            std::cout << "Tour validation: PASSED" << std::endl;
        } else {
            std::cout << "Tour validation: FAILED" << std::endl;
        }
        std::cout << std::endl;

        // Print memory statistics
        UmpireAllocators::printStatistics();
        std::cout << std::endl;

        // Cleanup
        UmpireAllocators::cleanup();

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
