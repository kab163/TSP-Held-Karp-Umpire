#include "tsp/UmpireAllocators.hpp"
#include <iostream>

#ifdef USE_UMPIRE
#include <umpire/ResourceManager.hpp>
#include <umpire/strategy/QuickPool.hpp>
#endif

namespace tsp {

bool UmpireAllocators::initialized_ = false;

void UmpireAllocators::initialize() {
    if (initialized_) {
        std::cout << "Umpire allocators already initialized" << std::endl;
        return;
    }

#ifdef USE_UMPIRE
    auto& rm = umpire::ResourceManager::getInstance();

    // Get base HOST allocator
    auto host_alloc = rm.getAllocator("HOST");

    try {
        // Check if DP_POOL already exists
        rm.getAllocator("DP_POOL");
        std::cout << "DP_POOL already exists" << std::endl;
    } catch (...) {
        // Create QuickPool for DP table (large, uniform allocations)
        auto dp_alloc = rm.makeAllocator<umpire::strategy::QuickPool>(
            "DP_POOL",
            host_alloc,
            100 * 1024 * 1024,  // 100MB initial size
            10 * 1024 * 1024    // 10MB coalesce threshold
        );
        std::cout << "Created DP_POOL allocator (QuickPool: 100MB initial, 10MB coalesce)" << std::endl;
    }

    try {
        // Check if TOUR_POOL already exists
        rm.getAllocator("TOUR_POOL");
        std::cout << "TOUR_POOL already exists" << std::endl;
    } catch (...) {
        // Create QuickPool for tour data (smaller allocations)
        auto tour_alloc = rm.makeAllocator<umpire::strategy::QuickPool>(
            "TOUR_POOL",
            host_alloc,
            1 * 1024 * 1024,    // 1MB initial size
            100 * 1024          // 100KB coalesce threshold
        );
        std::cout << "Created TOUR_POOL allocator (QuickPool: 1MB initial, 100KB coalesce)" << std::endl;
    }
#else
    std::cout << "Umpire not enabled, using standard allocators" << std::endl;
#endif

    initialized_ = true;
}

void UmpireAllocators::cleanup() {
    if (!initialized_) return;

#ifdef USE_UMPIRE
    std::cout << "\n=== Final Umpire Statistics ===" << std::endl;
    printStatistics();
#endif

    initialized_ = false;
}

void UmpireAllocators::printStatistics() {
#ifdef USE_UMPIRE
    auto& rm = umpire::ResourceManager::getInstance();

    try {
        auto host_alloc = rm.getAllocator("HOST");
        std::cout << "HOST allocator:" << std::endl;
        std::cout << "  Current size: " << host_alloc.getCurrentSize() << " bytes" << std::endl;
        std::cout << "  High watermark: " << host_alloc.getHighWatermark() << " bytes" << std::endl;

        auto dp_alloc = rm.getAllocator("DP_POOL");
        std::cout << "DP_POOL allocator:" << std::endl;
        std::cout << "  Current size: " << dp_alloc.getCurrentSize() << " bytes" << std::endl;
        std::cout << "  High watermark: " << dp_alloc.getHighWatermark() << " bytes" << std::endl;

        auto tour_alloc = rm.getAllocator("TOUR_POOL");
        std::cout << "TOUR_POOL allocator:" << std::endl;
        std::cout << "  Current size: " << tour_alloc.getCurrentSize() << " bytes" << std::endl;
        std::cout << "  High watermark: " << tour_alloc.getHighWatermark() << " bytes" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error printing statistics: " << e.what() << std::endl;
    }
#else
    std::cout << "Umpire statistics not available (USE_UMPIRE not defined)" << std::endl;
#endif
}

#ifdef USE_UMPIRE
umpire::Allocator UmpireAllocators::getHostAllocator() {
    auto& rm = umpire::ResourceManager::getInstance();
    return rm.getAllocator("HOST");
}

umpire::Allocator UmpireAllocators::getDPPoolAllocator() {
    auto& rm = umpire::ResourceManager::getInstance();
    return rm.getAllocator("DP_POOL");
}

umpire::Allocator UmpireAllocators::getTourPoolAllocator() {
    auto& rm = umpire::ResourceManager::getInstance();
    return rm.getAllocator("TOUR_POOL");
}
#endif

} // namespace tsp
