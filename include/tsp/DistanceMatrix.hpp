#ifndef TSP_DISTANCE_MATRIX_HPP
#define TSP_DISTANCE_MATRIX_HPP

#include "City.hpp"
#include <vector>

namespace tsp {

class DistanceMatrix {
public:
    DistanceMatrix(const std::vector<City>& cities);
    ~DistanceMatrix();

    // Get distance between two cities
    double getDistance(int i, int j) const;

    // Get number of cities
    int size() const { return n_; }

private:
    int n_;           // Number of cities
    double* matrix_;  // Flat array: matrix_[i * n_ + j]

    void allocate();
    void deallocate();
    void compute(const std::vector<City>& cities);
};

} // namespace tsp

#endif // TSP_DISTANCE_MATRIX_HPP
