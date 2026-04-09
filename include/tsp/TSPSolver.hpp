#ifndef TSP_TSP_SOLVER_HPP
#define TSP_TSP_SOLVER_HPP

#include "Tour.hpp"
#include "DistanceMatrix.hpp"

namespace tsp {

// Abstract base class for TSP solvers
class TSPSolver {
public:
    TSPSolver(const DistanceMatrix& distMatrix) : distMatrix_(distMatrix) {}
    virtual ~TSPSolver() {}

    // Solve TSP and return optimal tour
    virtual Tour solve() = 0;

protected:
    const DistanceMatrix& distMatrix_;
};

} // namespace tsp

#endif // TSP_TSP_SOLVER_HPP
