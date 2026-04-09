#include "tsp/Tour.hpp"
#include <algorithm>
#include <set>

namespace tsp {

Tour::Tour() : length_(0.0) {}

Tour::Tour(const std::vector<int>& cities, double length)
    : cities_(cities), length_(length) {}

bool Tour::isValid(int n) const {
    if (cities_.empty()) return false;
    if (cities_.front() != cities_.back()) return false;  // Must start and end at same city
    if (cities_.size() != static_cast<size_t>(n + 1)) return false;  // Must visit n cities plus return

    // Check all cities are visited exactly once (except start/end)
    std::set<int> visited;
    for (size_t i = 0; i < cities_.size() - 1; ++i) {
        if (cities_[i] < 0 || cities_[i] >= n) return false;
        visited.insert(cities_[i]);
    }

    return visited.size() == static_cast<size_t>(n);
}

} // namespace tsp
