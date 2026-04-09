cmake_minimum_required(VERSION 3.14)
project(TSPMiniApp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Umpire submodule
option(USE_UMPIRE "Enable Umpire memory management" ON)
if(USE_UMPIRE)
    # Disable Umpire tests and examples for faster builds
    set(ENABLE_TESTS OFF CACHE BOOL "" FORCE)
    set(ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(ENABLE_BENCHMARKS OFF CACHE BOOL "" FORCE)
    set(ENABLE_DOCS OFF CACHE BOOL "" FORCE)

    add_subdirectory(tpl/umpire)
    add_compile_definitions(USE_UMPIRE)
endif()

# Main library
add_library(tsp_lib
    src/DistanceMatrix.cpp
    src/Tour.cpp
    src/HeldKarpSolver.cpp
    src/UmpireAllocators.cpp
)
target_include_directories(tsp_lib PUBLIC include)
if(USE_UMPIRE)
    target_link_libraries(tsp_lib PUBLIC umpire)
endif()

# Main executable
add_executable(tsp_solver apps/tsp_main.cpp)
target_link_libraries(tsp_solver tsp_lib)

# Tests
enable_testing()
add_executable(test_distance_matrix tests/test_distance_matrix.cpp)
target_link_libraries(test_distance_matrix tsp_lib)
add_test(NAME DistanceMatrix COMMAND test_distance_matrix)

add_executable(test_umpire_integration tests/test_umpire_integration.cpp)
target_link_libraries(test_umpire_integration tsp_lib)
add_test(NAME UmpireIntegration COMMAND test_umpire_integration)

add_executable(test_held_karp tests/test_held_karp.cpp)
target_link_libraries(test_held_karp tsp_lib)
add_test(NAME HeldKarp COMMAND test_held_karp)
