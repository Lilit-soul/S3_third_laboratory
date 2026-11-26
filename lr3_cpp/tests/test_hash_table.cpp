#include <gtest/gtest.h>
#include "HashTable.hpp"
#include <string>
#include <cstdio>

TEST(HashTableTest, EmptyOnCreate) {
  HashTable<int> h;
  EXPECT_EQ(h.size(), 0u);
  EXPECT_GT(h.capacity(), 0u);
}

TEST(HashTableTest, InsertGet) {
  HashTable<int> h;
  h.insert("apple", 10);
  int v = 0;
  EXPECT_TRUE(h.get("apple", v));
  EXPECT_EQ(v, 10);
  EXPECT_EQ(h.size(), 1u);
}

TEST(HashTableTest, GetMissing) {
  HashTable<int> h;
  int v = 0;
  EXPECT_FALSE(h.get("missing", v));
}

TEST(HashTableTest, InsertOverwrites) {
  HashTable<int> h;
  h.insert("k", 1);
  h.insert("k", 2);
  int v = 0;
  EXPECT_TRUE(h.get("k", v));
  EXPECT_EQ(v, 2);
  EXPECT_EQ(h.size(), 1u);
}

TEST(HashTableTest, Contains) {
  HashTable<int> h;
  h.insert("x", 1);
  EXPECT_TRUE(h.contains("x"));
  EXPECT_FALSE(h.contains("y"));
}

TEST(HashTableTest, RemoveHead) {
  HashTable<int> h(1);
  h.insert("a", 1);
  h.insert("b", 2);
  EXPECT_TRUE(h.remove("a"));
  EXPECT_FALSE(h.contains("a"));
  EXPECT_TRUE(h.contains("b"));
}

TEST(HashTableTest, RemoveMiddle) {
  HashTable<int> h(1);
  h.insert("a", 1);
  h.insert("b", 2);
  h.insert("c", 3);
  EXPECT_TRUE(h.remove("b"));
  EXPECT_FALSE(h.contains("b"));
  EXPECT_EQ(h.size(), 2u);
}

TEST(HashTableTest, RemoveTail) {
  HashTable<int> h(1);
  h.insert("a", 1);
  h.insert("b", 2);
  h.insert("c", 3);
  EXPECT_TRUE(h.remove("c"));
  EXPECT_FALSE(h.contains("c"));
  EXPECT_TRUE(h.contains("a"));
  EXPECT_TRUE(h.contains("b"));
  EXPECT_EQ(h.size(), 2u);
}

TEST(HashTableTest, RemoveMissing) {
  HashTable<int> h;
  EXPECT_FALSE(h.remove("nope"));
}

TEST(HashTableTest, Clear) {
  HashTable<int> h;
  h.insert("a", 1);
  h.insert("b", 2);
  h.clear();
  EXPECT_EQ(h.size(), 0u);
  EXPECT_FALSE(h.contains("a"));
}

TEST(HashTableTest, ReuseAfterClear) {
  HashTable<int> h;
  h.insert("a", 1);
  h.insert("b", 2);
  h.clear();
  EXPECT_EQ(h.size(), 0u);
  
  h.insert("x", 100);
  EXPECT_EQ(h.size(), 1u);
  int v = 0;
  EXPECT_TRUE(h.get("x", v));
  EXPECT_EQ(v, 100);
  EXPECT_FALSE(h.contains("a"));
  EXPECT_FALSE(h.contains("b"));
}

TEST(HashTableTest, CollisionChaining) {
  HashTable<int> h(1);
  h.insert("apple", 10);
  h.insert("banana", 20);
  h.insert("cherry", 30);
  int v = 0;
  EXPECT_TRUE(h.get("apple", v)); EXPECT_EQ(v, 10);
  EXPECT_TRUE(h.get("banana", v)); EXPECT_EQ(v, 20);
  EXPECT_TRUE(h.get("cherry", v)); EXPECT_EQ(v, 30);
  EXPECT_EQ(h.size(), 3u);
  EXPECT_TRUE(h.remove("banana"));
  EXPECT_FALSE(h.get("banana", v));
  EXPECT_TRUE(h.get("apple", v));
}

TEST(HashTableTest, EmptyAndLongKeys) {
  HashTable<int> h;
  h.insert("", 42);
  std::string longKey(1000, 'x');
  h.insert(longKey, 99);
  
  int v = 0;
  EXPECT_TRUE(h.get("", v));
  EXPECT_EQ(v, 42);
  EXPECT_TRUE(h.get(longKey, v));
  EXPECT_EQ(v, 99);
  
  EXPECT_TRUE(h.remove(""));
  EXPECT_FALSE(h.contains(""));
}

TEST(HashTableTest, BinarySerializationEmpty) {
  HashTable<int> empty;
  empty.saveBinary("test_hash_empty.bin");
  HashTable<int> loaded;
  loaded.loadBinary("test_hash_empty.bin");
  EXPECT_EQ(loaded.size(), 0u);
  std::remove("test_hash_empty.bin");
}

TEST(HashTableTest, LoadIntoNonEmpty) {
  HashTable<int> h1(10);
  h1.insert("key1", 100);
  h1.insert("key2", 200);
  h1.saveBinary("test_hash_load.bin");
  
  HashTable<int> h2(10);
  h2.insert("junk", 999);
  h2.loadBinary("test_hash_load.bin");
  
  EXPECT_EQ(h2.size(), 2u);
  EXPECT_FALSE(h2.contains("junk"));
  int v = 0;
  EXPECT_TRUE(h2.get("key1", v));
  EXPECT_EQ(v, 100);
  EXPECT_TRUE(h2.get("key2", v));
  EXPECT_EQ(v, 200);
  
  std::remove("test_hash_load.bin");
}

TEST(HashTableTest, LoadNonExistentFile) {
  HashTable<int> h;
  EXPECT_THROW(h.loadBinary("non_existent_file.bin"), std::runtime_error);
}

TEST(HashTableTest, BinarySerialization) {
  HashTable<int> h(10);
  h.insert("key1", 100);
  h.insert("key2", 200);
  h.insert("key3", 300);
  h.saveBinary("test_hash.bin");
  
  HashTable<int> h2(10);
  h2.loadBinary("test_hash.bin");
  
  int v = 0;
  EXPECT_EQ(h2.size(), 3u);
  EXPECT_TRUE(h2.get("key1", v)); EXPECT_EQ(v, 100);
  EXPECT_TRUE(h2.get("key2", v)); EXPECT_EQ(v, 200);
  EXPECT_TRUE(h2.get("key3", v)); EXPECT_EQ(v, 300);
  
  std::remove("test_hash.bin");
}

TEST(HashTableTest, TextSerialization) {
    HashTable<int> h(10);
    h.insert("k1", 100);
    h.insert("k2", 200);
    h.saveText("test_hash.txt");
    
    HashTable<int> h2(10);
    h2.loadText("test_hash.txt");
    
    EXPECT_EQ(h2.size(), 2u);
    int v = 0;
    EXPECT_TRUE(h2.get("k1", v));
    EXPECT_EQ(v, 100);
    EXPECT_TRUE(h2.get("k2", v));
    EXPECT_EQ(v, 200);
    std::remove("test_hash.txt");
}

TEST(HashTableTest, TextLoadNonExistent) {
    HashTable<int> h;
    EXPECT_THROW(h.loadText("nonexistent.txt"), std::runtime_error);
}