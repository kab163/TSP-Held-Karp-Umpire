#include "tsp/DistanceMatrix.hpp"
#include <stdexcept>
#include <limits>

#ifdef USE_UMPIRE
#include <umpire/ResourceManager.hpp>
#endif

namespace tsp {

DistanceMatrix::DistanceMatrix(const std::vector<City>& cities)
    : n_(cities.size()), matrix_(nullptr) {
    if (n_ == 0) {
        throw std::invalid_argument("Cannot create distance matrix with 0 cities");
    }
    allocate();
    compute(cities);
}

DistanceMatrix::~DistanceMatrix() {
    deallocate();
}

void DistanceMatrix::allocate() {
    size_t size = n_ * n_;
#ifdef USE_UMPIRE
    auto& rm = umpire::ResourceManager::getInstance();
    auto alloc = rm.getAllocator("HOST");
    matrix_ = static_cast<double*>(alloc.allocate(size * sizeof(double)));
#else
    matrix_ = new double[size];
#endif
}

void DistanceMatrix::deallocate() {
    if (matrix_ != nullptr) {
#ifdef USE_UMPIRE
        auto& rm = umpire::ResourceManager::getInstance();
        auto alloc = rm.getAllocator("HOST");
        alloc.deallocate(matrix_);
#else
        delete[] matrix_;
#endif
        matrix_ = nullptr;
    }
}

void DistanceMatrix::compute(const std::vector<City>& cities) {
    for (int i = 0; i < n_; ++i) {
        for (int j = 0; j < n_; ++j) {
            if (i == j) {
                matrix_[i * n_ + j] = 0.0;
            } else {
                matrix_[i * n_ + j] = cities[i].distanceTo(cities[j]);
            }
        }
    }
}

double DistanceMatrix::getDistance(int i, int j) const {
    if (i < 0 || i >= n_ || j < 0 || j >= n_) {
        throw std::out_of_range("City index out of range");
    }
    return matrix_[i * n_ + j];
}

} // namespace tsp
