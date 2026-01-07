# ArrayList

This is a header-only C++ dynamic array implementation with automatic resizing.
The purpose of this project was to familiarise myself with the C++ language and modern memory management using smart pointers. 

## Usage with FetchContent

Add to your `CMakeLists.txt`:

```cmake
include(FetchContent)
FetchContent_Declare(
    arraylist
    GIT_REPOSITORY https://github.com/kostantinoss/arraylist.git
    GIT_TAG v1.0.0
)
FetchContent_MakeAvailable(arraylist)

target_link_libraries(your_target PRIVATE arraylist::arraylist)
```

In your code:

```cpp
#include <arraylist/arraylist.hpp>

int main() {
    arraylist::ArrayList list;
    list.append(10);
    list.append(20);
    
    std::cout << list[0] << std::endl;  // 10
    return 0;
}
```

## Building from Source

```bash
cmake -B build
cmake --build build
```

Options:
- `-DEXAMPLES=ON/OFF` - Build examples (default: ON)
- `-DTESTS=ON/OFF` - Build tests (default: ON)
- `-DBENCHMARKS=ON/OFF` - Build benchmarks (default: ON)

Run tests:
```bash
cd build && ctest
```

Run benchmarks:
```bash
./build/benchmark_arralylist --benchmark_time_unit=ms
```

## Requirements

- C++17 or later
- CMake 3.20 or later

