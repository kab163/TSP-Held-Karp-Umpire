#ifndef TSP_UMPIRE_ALLOCATORS_HPP
#define TSP_UMPIRE_ALLOCATORS_HPP

#ifdef USE_UMPIRE
#include <umpire/Allocator.hpp>
#endif

namespace tsp {

class UmpireAllocators {
public:
    // Initialize Umpire allocators
    static void initialize();

    // Cleanup and print final statistics
    static void cleanup();

    // Print memory statistics
    static void printStatistics();

#ifdef USE_UMPIRE
    // Get specific allocators (returns by value)
    static umpire::Allocator getHostAllocator();
    static umpire::Allocator getDPPoolAllocator();
    static umpire::Allocator getTourPoolAllocator();
#endif

private:
    static bool initialized_;
};

} // namespace tsp

#endif // TSP_UMPIRE_ALLOCATORS_HPP
