#include "tsp/HeldKarpSolver.hpp"
#include "tsp/UmpireAllocators.hpp"
#include <iostream>
#include <stdexcept>
#include <cmath>

#ifdef USE_UMPIRE
#include <umpire/ResourceManager.hpp>
#endif

namespace tsp {

constexpr double INF = std::numeric_limits<double>::infinity();

HeldKarpSolver::HeldKarpSolver(const DistanceMatrix& distMatrix)
    : TSPSolver(distMatrix), n_(distMatrix.size()), dp_(nullptr), parent_(nullptr) {

    if (n_ > 20) {
        std::cout << "Warning: n=" << n_ << " will require significant memory (~"
                  << (n_ * (1LL << n_) * (sizeof(double) + sizeof(int)) / (1024.0 * 1024.0))
                  << " MB)" << std::endl;
    }

    if (n_ > 24) {
        throw std::runtime_error("Too many cities (n > 24). Memory requirements too large.");
    }
}

HeldKarpSolver::~HeldKarpSolver() {
    deallocateMemory();
}

void HeldKarpSolver::allocateMemory() {
    long long numSubsets = 1LL << n_;  // 2^n
    long long dpSize = numSubsets * n_;

#ifdef USE_UMPIRE
    auto& rm = umpire::ResourceManager::getInstance();
    auto dp_alloc = rm.getAllocator("DP_POOL");

    dp_ = static_cast<double*>(dp_alloc.allocate(dpSize * sizeof(double)));
    parent_ = static_cast<int*>(dp_alloc.allocate(dpSize * sizeof(int)));

    std::cout << "Allocated DP table: " << (dpSize * sizeof(double) / 1024.0 / 1024.0)
              << " MB for dp, " << (dpSize * sizeof(int) / 1024.0 / 1024.0)
              << " MB for parent" << std::endl;
#else
    dp_ = new double[dpSize];
    parent_ = new int[dpSize];
#endif
}

void HeldKarpSolver::deallocateMemory() {
    if (dp_ != nullptr) {
#ifdef USE_UMPIRE
        auto& rm = umpire::ResourceManager::getInstance();
        auto dp_alloc = rm.getAllocator("DP_POOL");
        dp_alloc.deallocate(dp_);
        dp_alloc.deallocate(parent_);
#else
        delete[] dp_;
        delete[] parent_;
#endif
        dp_ = nullptr;
        parent_ = nullptr;
    }
}

void HeldKarpSolver::initializeDP() {
    long long numSubsets = 1LL << n_;
    long long dpSize = numSubsets * n_;

    // Initialize all to infinity
    for (long long i = 0; i < dpSize; ++i) {
        dp_[i] = INF;
        parent_[i] = -1;
    }

    // Base case: start from city 0 with just {0}
    int startMask = 1 << 0;  // Binary: 0001 (only city 0)
    dp_[getIndex(startMask, 0)] = 0.0;
}

void HeldKarpSolver::computeDP() {
    int fullMask = (1 << n_) - 1;  // All cities

    // Iterate over all subsets in order of increasing size
    for (int mask = 1; mask <= fullMask; ++mask) {
        // Skip subsets that don't include city 0 (start city)
        if (!isBitSet(mask, 0)) continue;

        // For each city in the subset as the last city
        for (int last = 0; last < n_; ++last) {
            if (!isBitSet(mask, last)) continue;

            int currentIdx = getIndex(mask, last);

            // Special case: only start city
            if (mask == (1 << 0) && last == 0) {
                continue;  // Already initialized
            }

            // Try all possible previous cities
            int prevMask = clearBit(mask, last);
            for (int prev = 0; prev < n_; ++prev) {
                if (!isBitSet(prevMask, prev)) continue;

                int prevIdx = getIndex(prevMask, prev);
                double cost = dp_[prevIdx] + distMatrix_.getDistance(prev, last);

                if (cost < dp_[currentIdx]) {
                    dp_[currentIdx] = cost;
                    parent_[currentIdx] = prev;
                }
            }
        }
    }
}

Tour HeldKarpSolver::reconstructTour() {
    int fullMask = (1 << n_) - 1;

    // Special case: single city
    if (n_ == 1) {
        std::vector<int> tour = {0, 0};  // Start and end at city 0
        return Tour(tour, 0.0);
    }

    // Find the best last city (ending at any city, then returning to 0)
    double minCost = INF;
    int bestLast = -1;

    for (int last = 1; last < n_; ++last) {
        int idx = getIndex(fullMask, last);
        double cost = dp_[idx] + distMatrix_.getDistance(last, 0);

        if (cost < minCost) {
            minCost = cost;
            bestLast = last;
        }
    }

    if (bestLast == -1 || std::isinf(minCost)) {
        throw std::runtime_error("No valid tour found");
    }

    // Reconstruct the tour by backtracking
    std::vector<int> tour;
    tour.push_back(0);  // Start at city 0

    int mask = fullMask;
    int city = bestLast;

    while (city != 0) {
        tour.push_back(city);
        int idx = getIndex(mask, city);
        int prevCity = parent_[idx];
        mask = clearBit(mask, city);
        city = prevCity;
    }

    tour.push_back(0);  // Return to start

    return Tour(tour, minCost);
}

Tour HeldKarpSolver::solve() {
    std::cout << "Solving TSP with Held-Karp algorithm for " << n_ << " cities..." << std::endl;

    allocateMemory();
    initializeDP();
    computeDP();
    Tour tour = reconstructTour();
    deallocateMemory();

    std::cout << "Solution found with length: " << tour.getLength() << std::endl;

    return tour;
}

} // namespace tsp
