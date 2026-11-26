#include <gtest/gtest.h>
#include "DoublyLinkedList.hpp"
#include <stdexcept>
#include <string>
#include <cstdio>

TEST(DoublyListTest, EmptyOnCreate) {
  DoublyLinkedList l;
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0u);
  EXPECT_THROW(l.front(), std::out_of_range);
  EXPECT_THROW(l.back(), std::out_of_range);
}

TEST(DoublyListTest, PushFrontAndBack) {
  DoublyLinkedList l;
  l.push_back("10");
  l.push_front("20");
  l.push_back("30");
  EXPECT_EQ(l.size(), 3u);
  EXPECT_EQ(l.front(), "20");
  EXPECT_EQ(l.back(), "30");
  EXPECT_EQ(l.at(1), "10");
  const DoublyLinkedList& cl = l;
  EXPECT_EQ(cl.front(), "20");
  EXPECT_EQ(cl.back(), "30");
  EXPECT_EQ(cl.at(1), "10");
}

TEST(DoublyListTest, InsertAfterAndBefore) {
  DoublyLinkedList l;
  l.push_back("10");
  l.push_back("30");
  l.insert_after("10", "20");
  EXPECT_EQ(l.at(1), "20");
  l.insert_before("10", "5");
  EXPECT_EQ(l.front(), "5");
  l.insert_before("30", "25");
  EXPECT_EQ(l.back(), "30");
  EXPECT_EQ(l.at(3), "25");
  EXPECT_THROW(l.insert_after("99", "0"), std::runtime_error);
  EXPECT_THROW(l.insert_before("99", "0"), std::runtime_error);
}

TEST(DoublyListTest, InsertAfterTail) {
  DoublyLinkedList l;
  l.push_back("A");
  l.push_back("B");
  l.insert_after("B", "C");
  EXPECT_EQ(l.size(), 3u);
  EXPECT_EQ(l.back(), "C");
  EXPECT_EQ(l.at(2), "C");
  l.pop_back();
  EXPECT_EQ(l.back(), "B");
}

TEST(DoublyListTest, PopFrontAndBack) {
  DoublyLinkedList l;
  l.push_back("1");
  l.push_back("2");
  l.push_back("3");
  l.pop_front();
  EXPECT_EQ(l.front(), "2");
  l.pop_back();
  EXPECT_EQ(l.back(), "2");
  EXPECT_EQ(l.size(), 1u);
  l.pop_front();
  EXPECT_TRUE(l.empty());
  EXPECT_THROW(l.pop_front(), std::out_of_range);
  EXPECT_THROW(l.pop_back(), std::out_of_range);
}

TEST(DoublyListTest, Remove) {
  DoublyLinkedList l;
  l.push_back("1");
  l.push_back("2");
  l.push_back("3");
  EXPECT_TRUE(l.remove("1"));
  EXPECT_EQ(l.front(), "2");
  EXPECT_TRUE(l.remove("3"));
  EXPECT_EQ(l.back(), "2");
  EXPECT_TRUE(l.remove("2"));
  EXPECT_TRUE(l.empty());
  EXPECT_FALSE(l.remove("99"));
}

TEST(DoublyListTest, RemoveMiddleLong) {
  DoublyLinkedList l;
  l.push_back("A");
  l.push_back("B");
  l.push_back("C");
  l.push_back("D");
  l.push_back("E");
  EXPECT_TRUE(l.remove("C"));
  EXPECT_EQ(l.size(), 4u);
  EXPECT_EQ(l.at(0), "A");
  EXPECT_EQ(l.at(1), "B");
  EXPECT_EQ(l.at(2), "D");
  EXPECT_EQ(l.at(3), "E");
  EXPECT_EQ(l.front(), "A");
  EXPECT_EQ(l.back(), "E");
}

TEST(DoublyListTest, RemoveBefore) {
  DoublyLinkedList l;
  l.push_back("10");
  l.push_back("20");
  l.push_back("30");
  EXPECT_TRUE(l.remove_before("20"));
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.front(), "20");
  EXPECT_TRUE(l.remove_before("30"));
  EXPECT_EQ(l.size(), 1u);
  EXPECT_EQ(l.front(), "30");
  EXPECT_FALSE(l.remove_before("30"));
  EXPECT_FALSE(l.remove_before("99"));
}

TEST(DoublyListTest, RemoveAfter) {
  DoublyLinkedList l;
  l.push_back("10");
  l.push_back("20");
  l.push_back("30");
  EXPECT_TRUE(l.remove_after("10"));
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.at(1), "30");
  EXPECT_FALSE(l.remove_after("30"));
  EXPECT_FALSE(l.remove_after("99"));
}

TEST(DoublyListTest, ContainsAndAtOutOfRange) {
  DoublyLinkedList l;
  l.push_back("10");
  EXPECT_TRUE(l.contains("10"));
  EXPECT_FALSE(l.contains("20"));
  EXPECT_THROW(l.at(5), std::out_of_range);
  const DoublyLinkedList& cl = l;
  EXPECT_THROW(cl.at(5), std::out_of_range);
}

TEST(DoublyListTest, Clear) {
  DoublyLinkedList l;
  l.push_back("1");
  l.push_back("2");
  l.clear();
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0u);
}

TEST(DoublyListTest, ReuseAfterClear) {
  DoublyLinkedList l;
  l.push_back("A");
  l.push_back("B");
  l.push_back("C");
  l.clear();
  EXPECT_TRUE(l.empty());
  
  l.push_back("X");
  EXPECT_EQ(l.size(), 1u);
  EXPECT_EQ(l.front(), "X");
  EXPECT_EQ(l.back(), "X");
  
  l.push_back("Y");
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.front(), "X");
  EXPECT_EQ(l.back(), "Y");
  
  l.pop_front();
  EXPECT_EQ(l.front(), "Y");
  EXPECT_EQ(l.back(), "Y");
}

TEST(DoublyListTest, DuplicateValues) {
  DoublyLinkedList l;
  l.push_back("A");
  l.push_back("B");
  l.push_back("A");
  EXPECT_EQ(l.size(), 3u);
  EXPECT_TRUE(l.remove("A"));
  EXPECT_EQ(l.size(), 2u);
  EXPECT_EQ(l.front(), "B");
  EXPECT_TRUE(l.contains("A"));
}

TEST(DoublyListTest, EmptyStrings) {
  DoublyLinkedList l;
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

TEST(DoublyListTest, BinarySerializationEmpty) {
  DoublyLinkedList empty;
  empty.saveBinary("test_doubly_empty.bin");
  DoublyLinkedList loaded;
  loaded.loadBinary("test_doubly_empty.bin");
  EXPECT_TRUE(loaded.empty());
  EXPECT_EQ(loaded.size(), 0u);
  std::remove("test_doubly_empty.bin");
}

TEST(DoublyListTest, LoadIntoNonEmpty) {
  DoublyLinkedList l1;
  l1.push_back("a");
  l1.push_back("b");
  l1.saveBinary("test_doubly_load.bin");
  
  DoublyLinkedList l2;
  l2.push_back("junk1");
  l2.push_back("junk2");
  l2.push_back("junk3");
  l2.loadBinary("test_doubly_load.bin");
  
  EXPECT_EQ(l2.size(), 2u);
  EXPECT_FALSE(l2.contains("junk1"));
  EXPECT_FALSE(l2.contains("junk2"));
  EXPECT_FALSE(l2.contains("junk3"));
  EXPECT_EQ(l2.at(0), "a");
  EXPECT_EQ(l2.at(1), "b");
  std::remove("test_doubly_load.bin");
}

TEST(DoublyListTest, LoadNonExistentFile) {
  DoublyLinkedList l;
  EXPECT_THROW(l.loadBinary("non_existent_file.bin"), std::runtime_error);
}

TEST(DoublyListTest, BinarySerialization) {
  DoublyLinkedList l;
  l.push_back("a");
  l.push_back("b");
  l.push_back("c");
  l.push_back("d");
  l.push_back("e");
  l.saveBinary("test_doubly.bin");
  
  DoublyLinkedList l2;
  l2.loadBinary("test_doubly.bin");
  
  EXPECT_EQ(l2.size(), 5u);
  EXPECT_EQ(l2.at(0), "a");
  EXPECT_EQ(l2.at(1), "b");
  EXPECT_EQ(l2.at(2), "c");
  EXPECT_EQ(l2.at(3), "d");
  EXPECT_EQ(l2.at(4), "e");
  EXPECT_EQ(l2.front(), "a");
  EXPECT_EQ(l2.back(), "e");
  
  std::remove("test_doubly.bin");
}

TEST(DoublyListTest, TextSerialization) {
    DoublyLinkedList l;
    l.push_back("X");
    l.push_back("Y");
    l.push_back("Z");
    l.saveText("test_doubly.txt");
    
    DoublyLinkedList l2;
    l2.loadText("test_doubly.txt");
    
    EXPECT_EQ(l2.size(), 3u);
    EXPECT_EQ(l2.at(0), "X");
    EXPECT_EQ(l2.at(1), "Y");
    EXPECT_EQ(l2.at(2), "Z");
    std::remove("test_doubly.txt");
}

TEST(DoublyListTest, TextLoadNonExistent) {
    DoublyLinkedList l;
    EXPECT_THROW(l.loadText("nonexistent.txt"), std::runtime_error);
}