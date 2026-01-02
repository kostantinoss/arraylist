#include <algorithm>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <utility>


namespace arraylist {

#define INITIALCAP  8
#define MAXLF       0.8 // in percentage   


    constexpr float loadFactor(int size, int capacity) {
        return (float)size / (float)capacity;
    }

    /**
    * Dynamic array that grows automatically when load factor exceeds 80%.
    * Uses unique_ptr for automatic memory management.
    */
    class ArrayList {
        std::unique_ptr<int[]> data;
        int capacity;
        int size;
        
        // Doubles capacity and copies existing elements
        void resizeList() {
            int newCapacity = 2 * capacity;
            std::unique_ptr<int[]> tempList = std::make_unique<int[]>(newCapacity);
            
            std::copy_n(data.get(), size, tempList.get());

            data = std::move(tempList);
            capacity = newCapacity;
        }

    public:
        ArrayList():
            capacity { INITIALCAP },
            size { 0 },
            data { std::make_unique<int[]>(INITIALCAP) } 
        {}

        ~ArrayList() = default;  // unique_ptr cleans up automatically

        // Copy constructor
        ArrayList(const ArrayList& other):
            capacity { other.capacity },
            size { other.size },
            data { std::make_unique<int[]>(other.capacity) } {
                std::copy_n(other.data.get(), other.size, data.get());
        }

        // Copy assignment
        ArrayList& operator=(const ArrayList& other) {
            if (this != &other) {
                capacity = other.capacity;
                size = other.size;
                data = std::make_unique<int[]>(other.capacity);
                std::copy_n(other.data.get(), other.size, data.get());
            }

            return *this;
        }

        // Move constructor
        ArrayList(ArrayList&& other) noexcept
            :capacity { other.capacity },
            size { other.size },
            data { std::move(other.data) } {
                other.data = nullptr;
                other.size = 0;
                other.capacity = 0;
        }

        // Move assignment
        ArrayList& operator=(ArrayList&& other) noexcept {
            if (this != &other) {
                capacity = other.capacity;
                size = other.size;
                data = std::move(other.data);
            
                other.capacity = 0;
                other.size = 0;
            }
            
            return *this;
        }

        void append(int item) {
            if (loadFactor(size, capacity) >= MAXLF) {
                resizeList();
            }
            data[size++] = item; 
        }

        // Bounds-checked array access
        int& operator[](int index) {
            if (index < 0 || index >= size) {
                throw std::out_of_range("Index out of bounds");
            }
            return data[index];
        }
        
        const int& operator[](int index) const {
            if (index < 0 || index >= size) {
                throw std::out_of_range("Index out of bounds");
            }
            return data[index];
        }

        void print() {
            for (int i = 0; i < size; i++) {
                std::printf("%d, ", data[i]);
            }
            std::printf("\n");
            printf("size: %d, capacity: %d \n", size, capacity);
        }
        
        int getCapacity() const {
            return capacity;
        }

        int getSize() const {
            return size;
        }

    };

}