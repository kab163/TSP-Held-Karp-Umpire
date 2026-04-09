#ifndef TSP_TOUR_HPP
#define TSP_TOUR_HPP

#include <vector>

namespace tsp {

class Tour {
public:
    Tour();
    Tour(const std::vector<int>& cities, double length);

    // Get the sequence of city IDs
    const std::vector<int>& getCities() const { return cities_; }

    // Get total tour length
    double getLength() const { return length_; }

    // Set tour data
    void setCities(const std::vector<int>& cities) { cities_ = cities; }
    void setLength(double length) { length_ = length; }

    // Check if tour is valid (visits all cities exactly once)
    bool isValid(int n) const;

private:
    std::vector<int> cities_;  // Sequence of city IDs
    double length_;            // Total tour length
};

} // namespace tsp

#endif // TSP_TOUR_HPP
