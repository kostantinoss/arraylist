#include <arraylist/arraylist.hpp>


int main() {
    arraylist::ArrayList list {};

    // Append a few elements
    list.append(10);
    list.append(20);
    list.append(30);

    list.print();

    return 0;
}







