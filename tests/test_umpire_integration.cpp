#include "tsp/UmpireAllocators.hpp"
#include <iostream>
#include <cassert>

#ifdef USE_UMPIRE
#include <umpire/ResourceManager.hpp>
#endif

using namespace tsp;

void test_allocator_initialization() {
    std::cout << "Testing Umpire allocator initialization..." << std::endl;

    UmpireAllocators::initialize();

#ifdef USE_UMPIRE
    auto& rm = umpire::ResourceManager::getInstance();

    // Verify allocators exist
    auto host = rm.getAllocator("HOST");
    auto dp_pool = rm.getAllocator("DP_POOL");
    auto tour_pool = rm.getAllocator("TOUR_POOL");

    std::cout << "  PASSED: All allocators initialized" << std::endl;
#else
    std::cout << "  PASSED: Umpire not enabled, using standard allocators" << std::endl;
#endif
}

void test_allocation_deallocation() {
    std::cout << "Testing allocation and deallocation..." << std::endl;

#ifdef USE_UMPIRE
    auto& rm = umpire::ResourceManager::getInstance();
    auto alloc = rm.getAllocator("DP_POOL");

    // Allocate some memory
    size_t size = 1000;
    double* data = static_cast<double*>(alloc.allocate(size * sizeof(double)));

    // Use the memory
    for (size_t i = 0; i < size; ++i) {
        data[i] = static_cast<double>(i);
    }

    // Verify
    assert(data[0] == 0.0);
    assert(data[999] == 999.0);

    // Deallocate
    alloc.deallocate(data);

    std::cout << "  PASSED: Allocation and deallocation" << std::endl;
#else
    std::cout << "  PASSED: Standard allocation (Umpire not enabled)" << std::endl;
#endif
}

void test_memory_statistics() {
    std::cout << "Testing memory statistics..." << std::endl;

    UmpireAllocators::printStatistics();

    std::cout << "  PASSED: Memory statistics printed" << std::endl;
}

int main() {
    std::cout << "=== Umpire Integration Tests ===" << std::endl;

    try {
        test_allocator_initialization();
        test_allocation_deallocation();
        test_memory_statistics();

        UmpireAllocators::cleanup();

        std::cout << "\nAll tests PASSED!" << std::endl;
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test FAILED: " << e.what() << std::endl;
        return 1;
    }
}
