#include <gtest/gtest.h>
#include "SinglyLinkedList.hpp"
#include <stdexcept>
#include <string>
#include <cstdio>

TEST(SinglyListTest, EmptyOnCreate) {
  SinglyLinkedList l;
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0u);
}

TEST(SinglyListTest, PushFront) {
  SinglyLinkedList l;
  l.push_front("10");
  l.push_front("20");
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.front(), "20");
}

TEST(SinglyListTest, PopFront) {
  SinglyLinkedList l;
  l.push_front("1");
  l.push_front("2");
  l.pop_front();
  EXPECT_EQ(l.size(), 1u);
  EXPECT_EQ(l.front(), "1");
}

TEST(SinglyListTest, PopFrontOnEmptyThrows) {
  SinglyLinkedList l;
  EXPECT_THROW(l.pop_front(), std::out_of_range);
}

TEST(SinglyListTest, FrontOnEmptyThrows) {
  SinglyLinkedList l;
  EXPECT_THROW(l.front(), std::out_of_range);
  const SinglyLinkedList& cl = l;
  EXPECT_THROW(cl.front(), std::out_of_range);
}

TEST(SinglyListTest, Contains) {
  SinglyLinkedList l;
  l.push_front("1");
  l.push_front("2");
  EXPECT_TRUE(l.contains("1"));
  EXPECT_TRUE(l.contains("2"));
  EXPECT_FALSE(l.contains("3"));
}

TEST(SinglyListTest, RemoveHead) {
  SinglyLinkedList l;
  l.push_front("1");
  l.push_front("2");
  EXPECT_TRUE(l.remove("2"));
  EXPECT_EQ(l.size(), 1u);
  EXPECT_EQ(l.front(), "1");
}

TEST(SinglyListTest, RemoveMiddle) {
  SinglyLinkedList l;
  l.push_front("1");
  l.push_front("2");
  l.push_front("3");
  EXPECT_TRUE(l.remove("2"));
  EXPECT_EQ(l.size(), 2u);
  EXPECT_FALSE(l.contains("2"));
}

TEST(SinglyListTest, RemoveNonExistent) {
  SinglyLinkedList l;
  l.push_front("1");
  EXPECT_FALSE(l.remove("99"));
  EXPECT_EQ(l.size(), 1u);
}

TEST(SinglyListTest, Clear) {
  SinglyLinkedList l;
  l.push_front("1");
  l.push_front("2");
  l.clear();
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0u);
}

TEST(SinglyListTest, PushBackAndBack) {
  SinglyLinkedList l;
  l.push_back("10");
  l.push_back("20");
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.back(), "20");
  const SinglyLinkedList& cl = l;
  EXPECT_EQ(cl.back(), "20");
}

TEST(SinglyListTest, InsertAfter) {
  SinglyLinkedList l;
  l.push_back("10");
  l.push_back("30");
  l.insert_after("10", "20");
  EXPECT_EQ(l.at(1), "20");
  EXPECT_THROW(l.insert_after("99", "5"), std::runtime_error);
}

TEST(SinglyListTest, InsertBefore) {
  SinglyLinkedList l;
  l.push_back("10");
  l.push_back("30");
  l.insert_before("30", "20");
  EXPECT_EQ(l.at(1), "20");
  l.insert_before("10", "5");
  EXPECT_EQ(l.front(), "5");
  EXPECT_THROW(l.insert_before("99", "5"), std::runtime_error);
}

TEST(SinglyListTest, PopBack) {
  SinglyLinkedList l;
  l.push_back("10");
  l.push_back("20");
  l.pop_back();
  EXPECT_EQ(l.size(), 1u);
  EXPECT_EQ(l.front(), "10");
  l.pop_back();
  EXPECT_TRUE(l.empty());
  EXPECT_THROW(l.pop_back(), std::out_of_range);
}

TEST(SinglyListTest, RemoveAfter) {
  SinglyLinkedList l;
  l.push_back("10");
  l.push_back("20");
  l.push_back("30");
  EXPECT_TRUE(l.remove_after("10"));
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.at(1), "30");
  EXPECT_FALSE(l.remove_after("30"));
  EXPECT_FALSE(l.remove_after("99"));
}

TEST(SinglyListTest, RemoveBefore) {
  SinglyLinkedList l;
  l.push_back("10");
  l.push_back("20");
  l.push_back("30");
  EXPECT_TRUE(l.remove_before("20"));
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.front(), "20");
  EXPECT_EQ(l.back(), "30");
  EXPECT_TRUE(l.remove_before("30"));
  EXPECT_EQ(l.size(), 1u);
  EXPECT_EQ(l.front(), "30");
  EXPECT_FALSE(l.remove_before("30"));
  EXPECT_FALSE(l.remove_before("99"));
  SinglyLinkedList empty;
  EXPECT_FALSE(empty.remove_before("10"));
}

TEST(SinglyListTest, RemoveBeforeMiddle) {
  SinglyLinkedList l;
  l.push_back("A");
  l.push_back("B");
  l.push_back("C");
  l.push_back("D");
  EXPECT_TRUE(l.remove_before("D"));
  EXPECT_EQ(l.size(), 3u);
  EXPECT_EQ(l.at(0), "A");
  EXPECT_EQ(l.at(1), "B");
  EXPECT_EQ(l.at(2), "D");
}

TEST(SinglyListTest, ValidAtAccess) {
    SinglyLinkedList l;
    l.push_back("A");
    l.push_back("B");
    l.push_back("C");
    l.push_back("D");
    
    EXPECT_EQ(l.at(0), "A");
    EXPECT_EQ(l.at(1), "B");
    EXPECT_EQ(l.at(2), "C");
    EXPECT_EQ(l.at(3), "D");
    
    const SinglyLinkedList& cl = l;
    EXPECT_EQ(cl.at(0), "A");
    EXPECT_EQ(cl.at(1), "B");
    EXPECT_EQ(cl.at(2), "C");
    EXPECT_EQ(cl.at(3), "D");
}

TEST(SinglyListTest, AtOutOfRange) {
  SinglyLinkedList l;
  l.push_back("10");
  EXPECT_THROW(l.at(5), std::out_of_range);
  const SinglyLinkedList& cl = l;
  EXPECT_THROW(cl.at(5), std::out_of_range);
}

TEST(SinglyListTest, BackOnEmptyThrows) {
  SinglyLinkedList l;
  EXPECT_THROW(l.back(), std::out_of_range);
  const SinglyLinkedList& cl = l;
  EXPECT_THROW(cl.back(), std::out_of_range);
}

TEST(SinglyListTest, DuplicateValues) {
  SinglyLinkedList l;
  l.push_back("A");
  l.push_back("B");
  l.push_back("A");
  EXPECT_EQ(l.size(), 3u);
  EXPECT_TRUE(l.remove("A"));
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.front(), "B");
  EXPECT_TRUE(l.contains("A"));
}

TEST(SinglyListTest, EmptyStrings) {
  SinglyLinkedList l;
  l.push_back("");
  l.push_back("non-empty");
  l.push_back("");
  EXPECT_EQ(l.size(), 3u);
  EXPECT_EQ(l.front(), "");
  EXPECT_EQ(l.back(), "");
  EXPECT_TRUE(l.contains(""));
  EXPECT_TRUE(l.remove(""));
  EXPECT_EQ(l.size(), 2u);
}

TEST(SinglyListTest, BinarySerializationEmpty) {
  SinglyLinkedList empty;
  empty.saveBinary("test_singly_empty.bin");
  SinglyLinkedList loaded;
  loaded.loadBinary("test_singly_empty.bin");
  EXPECT_TRUE(loaded.empty());
  EXPECT_EQ(loaded.size(), 0u);
  std::remove("test_singly_empty.bin");
}

TEST(SinglyListTest, LoadIntoNonEmpty) {
  SinglyLinkedList l1;
  l1.push_back("a");
  l1.push_back("b");
  l1.saveBinary("test_singly_load.bin");
  
  SinglyLinkedList l2;
  l2.push_back("junk1");
  l2.push_back("junk2");
  l2.push_back("junk3");
  l2.loadBinary("test_singly_load.bin");
  
  EXPECT_EQ(l2.size(), 2u);
  EXPECT_FALSE(l2.contains("junk1"));
  EXPECT_FALSE(l2.contains("junk2"));
  EXPECT_FALSE(l2.contains("junk3"));
  EXPECT_EQ(l2.at(0), "a");
  EXPECT_EQ(l2.at(1), "b");
  std::remove("test_singly_load.bin");
}

TEST(SinglyListTest, LoadNonExistentFile) {
  SinglyLinkedList l;
  EXPECT_THROW(l.loadBinary("non_existent_file.bin"), std::runtime_error);
}

TEST(SinglyListTest, BinarySerialization) {
  SinglyLinkedList l;
  l.push_back("a");
  l.push_back("b");
  l.push_back("c");
  l.push_back("d");
  l.push_back("e");
  l.saveBinary("test_singly.bin");
  
  SinglyLinkedList l2;
  l2.loadBinary("test_singly.bin");
  
  EXPECT_EQ(l2.size(), 5u);
  EXPECT_EQ(l2.at(0), "a");
  EXPECT_EQ(l2.at(1), "b");
  EXPECT_EQ(l2.at(2), "c");
  EXPECT_EQ(l2.at(3), "d");
  EXPECT_EQ(l2.at(4), "e");
  EXPECT_EQ(l2.front(), "a");
  EXPECT_EQ(l2.back(), "e");
  
  std::remove("test_singly.bin");
}
TEST(SinglyListTest, TextSerialization) {
    SinglyLinkedList l;
    l.push_back("A");
    l.push_back("B");
    l.push_back("C");
    l.saveText("test_singly.txt");
    
    SinglyLinkedList l2;
    l2.loadText("test_singly.txt");
    
    EXPECT_EQ(l2.size(), 3u);
    EXPECT_EQ(l2.at(0), "A");
    EXPECT_EQ(l2.at(1), "B");
    EXPECT_EQ(l2.at(2), "C");
    std::remove("test_singly.txt");
}

TEST(SinglyListTest, TextLoadNonExistent) {
    SinglyLinkedList l;
    EXPECT_THROW(l.loadText("nonexistent.txt"), std::runtime_error);
}