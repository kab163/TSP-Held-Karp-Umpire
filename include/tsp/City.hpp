#ifndef TSP_CITY_HPP
#define TSP_CITY_HPP

#include <string>
#include <cmath>

namespace tsp {

struct City {
    int id;
    double x;
    double y;
    std::string name;

    City() : id(0), x(0.0), y(0.0), name("") {}

    City(int id_, double x_, double y_, const std::string& name_ = "")
        : id(id_), x(x_), y(y_), name(name_) {}

    // Calculate Euclidean distance to another city
    double distanceTo(const City& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

} // namespace tsp

#endif // TSP_CITY_HPP
