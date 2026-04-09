#ifndef TSP_HELD_KARP_SOLVER_HPP
#define TSP_HELD_KARP_SOLVER_HPP

#include "TSPSolver.hpp"
#include <limits>

namespace tsp {

class HeldKarpSolver : public TSPSolver {
public:
    HeldKarpSolver(const DistanceMatrix& distMatrix);
    virtual ~HeldKarpSolver();

    // Solve TSP using Held-Karp algorithm
    Tour solve() override;

private:
    int n_;                // Number of cities
    double* dp_;           // DP table: dp_[mask * n_ + city]
    int* parent_;          // Parent tracking: parent_[mask * n_ + city]

    // Bit manipulation utilities
    inline bool isBitSet(int mask, int bit) const { return (mask & (1 << bit)) != 0; }
    inline int setBit(int mask, int bit) const { return mask | (1 << bit); }
    inline int clearBit(int mask, int bit) const { return mask & ~(1 << bit); }
    inline int countBits(int mask) const { return __builtin_popcount(mask); }

    // Flat array indexing
    inline int getIndex(int mask, int city) const { return mask * n_ + city; }

    // Core algorithm steps
    void allocateMemory();
    void deallocateMemory();
    void initializeDP();
    void computeDP();
    Tour reconstructTour();
};

} // namespace tsp

#endif // TSP_HELD_KARP_SOLVER_HPP
