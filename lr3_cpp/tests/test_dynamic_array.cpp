#include <gtest/gtest.h>
#include "DynamicArray.hpp"
#include <stdexcept>
#include <string>

TEST(DynamicArrayTest, DefaultCtorIsEmpty) {
    DynamicArray a;
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0u);
    EXPECT_EQ(a.capacity(), 0u);
}

TEST(DynamicArrayTest, CtorWithCapacity) {
    DynamicArray a(10);
    EXPECT_EQ(a.capacity(), 10u);
    EXPECT_TRUE(a.empty());
}

TEST(DynamicArrayTest, PushBackIncreasesSize) {
    DynamicArray a;
    a.push_back("42");
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], "42");
}

TEST(DynamicArrayTest, GrowOnOverflow) {
    DynamicArray a(1);
    a.push_back("1");
    a.push_back("2");
    EXPECT_GE(a.capacity(), 2u);
    EXPECT_EQ(a[1], "2");
}

TEST(DynamicArrayTest, PopBack) {
    DynamicArray a;
    a.push_back("1");
    a.push_back("2");
    a.pop_back();
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], "1");
}

TEST(DynamicArrayTest, Clear) {
    DynamicArray a;
    a.push_back("1");
    a.push_back("2");
    a.clear();
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0u);
}

TEST(DynamicArrayTest, PopBackOnEmptyThrows) {
    DynamicArray a;
    EXPECT_THROW(a.pop_back(), std::out_of_range);
}

TEST(DynamicArrayTest, IndexOutOfRangeThrows) {
    DynamicArray a;
    a.push_back("1");
    EXPECT_THROW(a[5], std::out_of_range);
    
    const DynamicArray& ca = a;
    EXPECT_THROW(ca[5], std::out_of_range); 
}

TEST(DynamicArrayTest, CopyConstructor) {
    DynamicArray a;
    a.push_back("10");
    DynamicArray b(a);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(b[0], "10");
}

TEST(DynamicArrayTest, CopyAssignment) {
    DynamicArray a;
    a.push_back("10");
    DynamicArray b;
    b = a;
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(b[0], "10");
}

TEST(DynamicArrayTest, MoveConstructor) {
    DynamicArray a;
    a.push_back("one");
    a.push_back("two");

    DynamicArray b(std::move(a));

    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.at(0), "one");
    EXPECT_EQ(b.at(1), "two");
}

TEST(DynamicArrayTest, MoveAssignment) {
    DynamicArray a;
    a.push_back("one");
    a.push_back("two");

    DynamicArray b;
    b.push_back("old");

    b = std::move(a);

    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.at(0), "one");
    EXPECT_EQ(b.at(1), "two");
}

TEST(DynamicArrayTest, ConstIndexAccess) {
    DynamicArray a;
    a.push_back("42");
    const DynamicArray& ca = a;
    EXPECT_EQ(ca[0], "42"); 
}

TEST(DynamicArrayTest, InsertAtIndex) {
    DynamicArray a;
    a.push_back("10");
    a.push_back("30"); 
    
    a.insert(1, "20");
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(a[0], "10");
    EXPECT_EQ(a[1], "20");
    EXPECT_EQ(a[2], "30");

    a.insert(0, "5");
    EXPECT_EQ(a[0], "5");

    a.insert(4, "40");
    EXPECT_EQ(a[4], "40");

    EXPECT_THROW(a.insert(10, "99"), std::out_of_range);
}

TEST(DynamicArrayTest, RemoveAtIndex) {
    DynamicArray a;
    a.push_back("10");
    a.push_back("20");
    a.push_back("30");
    
    a.remove_at(1);
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(a[1], "30");

    a.remove_at(0);
    EXPECT_EQ(a[0], "30");

    a.remove_at(0); // []
    EXPECT_TRUE(a.empty());

    EXPECT_THROW(a.remove_at(0), std::out_of_range);
}

TEST(DynamicArrayTest, SetAndAt) {
    DynamicArray a;
    a.push_back("10");
    a.push_back("20");
    
    a.set(0, "15"); 
    EXPECT_EQ(a[0], "15");
    
    EXPECT_EQ(a.at(1), "20");
    
    const DynamicArray& ca = a;
    EXPECT_EQ(ca.at(0), "15");

    EXPECT_THROW(a.set(5, "99"), std::out_of_range);
    EXPECT_THROW(a.at(5), std::out_of_range);
    EXPECT_THROW(ca.at(5), std::out_of_range);
}

TEST(DynamicArrayTest, ValidAtAccess) {
    DynamicArray a;
    a.push_back("A");
    a.push_back("B");
    a.push_back("C");
    a.push_back("D");
    
    EXPECT_EQ(a.at(0), "A");
    EXPECT_EQ(a.at(1), "B");
    EXPECT_EQ(a.at(2), "C");
    EXPECT_EQ(a.at(3), "D");
    
    const DynamicArray& ca = a;
    EXPECT_EQ(ca.at(0), "A");
    EXPECT_EQ(ca.at(1), "B");
    EXPECT_EQ(ca.at(2), "C");
    EXPECT_EQ(ca.at(3), "D");
}

TEST(DynamicArrayTest, BinarySerializationEmpty) {
    DynamicArray empty;
    empty.saveBinary("test_array_empty.bin");
    DynamicArray loaded;
    loaded.loadBinary("test_array_empty.bin");
    EXPECT_TRUE(loaded.empty());
    EXPECT_EQ(loaded.size(), 0u);
    std::remove("test_array_empty.bin");
}

TEST(DynamicArrayTest, LoadIntoNonEmpty) {
    DynamicArray a1;
    a1.push_back("apple");
    a1.push_back("banana");
    a1.push_back("cherry");
    a1.saveBinary("test_array_load.bin");
    
    DynamicArray a2;
    a2.push_back("junk1");
    a2.push_back("junk2");
    a2.loadBinary("test_array_load.bin");
    
    EXPECT_EQ(a2.size(), 3u);
    EXPECT_EQ(a2[0], "apple");
    EXPECT_EQ(a2[1], "banana");
    EXPECT_EQ(a2[2], "cherry");
    std::remove("test_array_load.bin");
}

TEST(DynamicArrayTest, LoadNonExistentFile) {
    DynamicArray a;
    EXPECT_THROW(a.loadBinary("non_existent_file.bin"), std::runtime_error);
}

TEST(DynamicArrayTest, EmptyAndLongStrings) {
    DynamicArray a;
    a.push_back("");
    a.push_back("non-empty");
    std::string longStr(1000, 'x');
    a.push_back(longStr);
    a.saveBinary("test_array_strings.bin");
    
    DynamicArray b;
    b.loadBinary("test_array_strings.bin");
    
    EXPECT_EQ(b.size(), 3u);
    EXPECT_EQ(b[0], "");
    EXPECT_EQ(b[1], "non-empty");
    EXPECT_EQ(b[2], longStr);
    
    std::remove("test_array_strings.bin");
}

TEST(DynamicArrayTest, BinarySerialization) {
    DynamicArray a;
    a.push_back("apple");
    a.push_back("banana");
    a.push_back("cherry");
    a.push_back("date");
    a.push_back("elderberry");
    a.saveBinary("test_array.bin");
    
    DynamicArray b;
    b.loadBinary("test_array.bin");
    
    EXPECT_EQ(b.size(), 5u);
    EXPECT_EQ(b[0], "apple");
    EXPECT_EQ(b[1], "banana");
    EXPECT_EQ(b[2], "cherry");
    EXPECT_EQ(b[3], "date");
    EXPECT_EQ(b[4], "elderberry");
    
    std::remove("test_array.bin");
}

TEST(DynamicArrayTest, TextSerialization) {
    DynamicArray a;
    a.push_back("1");
    a.push_back("2");
    a.push_back("3");
    a.saveText("test_array.txt");
    
    DynamicArray b;
    b.loadText("test_array.txt");
    
    EXPECT_EQ(b.size(), 3u);
    EXPECT_EQ(b[0], "1");
    EXPECT_EQ(b[1], "2");
    EXPECT_EQ(b[2], "3");
    std::remove("test_array.txt");
}

TEST(DynamicArrayTest, TextLoadNonExistent) {
    DynamicArray a;
    EXPECT_THROW(a.loadText("nonexistent.txt"), std::runtime_error);
}