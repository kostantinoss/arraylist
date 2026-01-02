#include <gtest/gtest.h>
#include <arraylist/arraylist.hpp>

// ================================
// Constructor tests
// ================================

TEST(TestList, TestInitialization) {
    arraylist::ArrayList list {};
    ASSERT_EQ(list.getSize(), 0);
    ASSERT_EQ(list.getCapacity(), INITIALCAP);
}


// ================================
// Test basic operations
// ================================

TEST(TestList, TestAppendEmptyList) {
    arraylist::ArrayList list {};
    list.append(1);
    ASSERT_EQ(list.getSize(), 1);
    ASSERT_EQ(list[0], 1);
    ASSERT_EQ(list.getCapacity(), INITIALCAP);
}

TEST(TestList, TestAppendFullList) {
    arraylist::ArrayList list { };
    for (int i = 0; i < 10; i++) {
        list.append(i);
    }
    ASSERT_EQ(list.getSize(), 10);
    
    for (int i = 0; i < 10; i++) {
        ASSERT_EQ(list[i], i);
    }
}

TEST(TestList, TestAccessItem) {
    arraylist::ArrayList list { };
    list.append(1);
    list.append(2);
    ASSERT_EQ(list[0], 1);
    ASSERT_EQ(list[1], 2);
}

TEST(TestList, TestAccessItemOutOfBounds) {
    arraylist::ArrayList list { };
    list.append(1);
    list.append(2);
    ASSERT_THROW(list[2], std::out_of_range);
    ASSERT_THROW(list[-1], std::out_of_range);
}


// ================================
// Test resize
// ================================

TEST(TestList, TestResize) {
    arraylist::ArrayList list { };
    ASSERT_EQ(list.getSize(), 0);
    ASSERT_EQ(list.getCapacity(), INITIALCAP);

    for (int i = 0; i < 10; i++) {
        list.append(i);
    }

    ASSERT_EQ(list.getSize(), 10);
    ASSERT_EQ(list.getCapacity(), 2 * INITIALCAP);

    for (int i = 0; i < 10; i++) {
        ASSERT_EQ(list[i], i);
    }
}


// ================================
// Test exceptions
// ================================

TEST(TestList, TestExceptionOutOfBounds) {
    arraylist::ArrayList list { };
    list.append(1);
    list.append(2);
    ASSERT_THROW(list[3], std::out_of_range);
    ASSERT_THROW(list[-3], std::out_of_range);
}


// =========================================
// Test copy constructor and copy assignment
// =========================================
TEST(TestList, TestCopyConstructor) {
    arraylist::ArrayList list { };
    list.append(1);
    list.append(2);

    arraylist::ArrayList list2 = list;

    ASSERT_EQ(list2.getSize(), 2);
    ASSERT_EQ(list2.getCapacity(), list.getCapacity());
    ASSERT_EQ(list2[0], 1);
    ASSERT_EQ(list2[1], 2);
}


TEST(TestList, TestCopyAssignment) {
    arraylist::ArrayList list { };
    list.append(1);
    list.append(2);

    arraylist::ArrayList list2 { };
    list2 = list;

    ASSERT_EQ(list2.getSize(), 2);
    ASSERT_EQ(list2.getCapacity(), list.getCapacity());
    ASSERT_EQ(list2[0], 1);
    ASSERT_EQ(list2[1], 2);
}


// =========================================
// Test move constructor and move assignment
// =========================================
TEST(TestList, TestMoveConstructor) {
    arraylist::ArrayList list { };
    list.append(1);
    list.append(2);

    arraylist::ArrayList list2 = std::move(list);

    ASSERT_EQ(list2.getSize(), 2);
    ASSERT_EQ(list2.getCapacity(), INITIALCAP);
    ASSERT_EQ(list2[0], 1);
    ASSERT_EQ(list2[1], 2);

    ASSERT_EQ(list.getSize(), 0);
    ASSERT_EQ(list.getCapacity(), 0);
    ASSERT_THROW(list[0], std::out_of_range);
    ASSERT_THROW(list[1], std::out_of_range);
}


TEST(TestList, TestMoveAssignment) {
    arraylist::ArrayList list { };
    list.append(1);
    list.append(2);

    arraylist::ArrayList list2 { };
    list2 = std::move(list);

    ASSERT_EQ(list2.getSize(), 2);
    ASSERT_EQ(list2.getCapacity(), INITIALCAP);
    ASSERT_EQ(list2[0], 1);
    ASSERT_EQ(list2[1], 2);

    ASSERT_EQ(list.getSize(), 0);
    ASSERT_EQ(list.getCapacity(), 0);
    ASSERT_THROW(list[0], std::out_of_range);
    ASSERT_THROW(list[1], std::out_of_range);
}


int main() {
    ::testing::InitGoogleTest();
    return RUN_ALL_TESTS();
}