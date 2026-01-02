cmake_minimum_required(VERSION 3.20)

project(ArrayList
    VERSION 1.0.0
    LANGUAGES CXX
)

# ============================================================
# Header only library
# ============================================================
add_library(arraylist INTERFACE)

target_include_directories(arraylist INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/>
)

target_compile_features(arraylist INTERFACE cxx_std_17)
add_library(arraylist::arraylist ALIAS arraylist)

# ============================================================
# Build examples
# ============================================================
option(EXAMPLES "Build examples" ON)

if (EXAMPLES)
    add_executable(examples)
    target_sources(examples
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/examples/basic.cpp
    )
    target_link_libraries(examples PRIVATE arraylist)
endif()

# ============================================================
# Build Tests
# ============================================================
option(TESTS "Build Tests" ON)

if (TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY  https://github.com/google/googletest.git
        GIT_TAG         v1.17.0
    )
    FetchContent_MakeAvailable(googletest)
    
    enable_testing()
    add_executable(tests)
    target_sources(tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_arraylist.cpp
    )
    target_link_libraries(tests
        PRIVATE
            arraylist
            GTest::gtest_main
    )
    include(GoogleTest)
    # gtest_discover_tests(tests)   // this did not work for some reason so I opted fot add_test instead
    add_test(NAME AllTests COMMAND tests)
endif()

# ============================================================
# Build Benchmarks
# ============================================================
option(BENCHMARKS "Build benchmarks" ON)

if (BENCHMARKS)
    include(FetchContent)
    FetchContent_Declare(
        benchmark
        GIT_REPOSITORY  https://github.com/google/benchmark.git
        GIT_TAG         v1.8.3
    )
    FetchContent_MakeAvailable(benchmark)
    
    add_executable(benchmark_arralylist)
    target_sources(benchmark_arralylist PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/benchmarks/benchmark_arralylist.cpp
    )
    target_link_libraries(benchmark_arralylist
        PRIVATE
            arraylist
            benchmark::benchmark
            benchmark::benchmark_main
    )
endif()