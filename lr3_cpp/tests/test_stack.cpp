#include <gtest/gtest.h>
#include "Stack.hpp"
#include <stdexcept>
#include <string>
#include <cstdio> 

TEST(StackTest, EmptyOnCreate) {
    Stack s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(StackTest, CtorWithCapacity) {
    Stack s(10);
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, PushAndTop) {
    Stack s;
    s.push("1");
    s.push("2");
    EXPECT_EQ(s.size(), 2u);
    EXPECT_EQ(s.top(), "2"); // LIFO
    
    const Stack& cs = s;
    EXPECT_EQ(cs.top(), "2");
}

TEST(StackTest, PopReturnsValue) {
    Stack s;
    s.push("10");
    s.push("20");
    EXPECT_EQ(s.pop(), "20"); 
    EXPECT_EQ(s.size(), 1u);
    EXPECT_EQ(s.top(), "10");
}

TEST(StackTest, ExceptionsOnEmpty) {
    Stack s;
    EXPECT_THROW(s.pop(), std::out_of_range);
    EXPECT_THROW(s.top(), std::out_of_range);
    const Stack& cs = s;
    EXPECT_THROW(cs.top(), std::out_of_range);
}

TEST(StackTest, GrowOnOverflow) {
    Stack s(1);
    s.push("1");
    s.push("2");
    s.push("3");
    EXPECT_EQ(s.size(), 3u);
    EXPECT_EQ(s.top(), "3");
}

TEST(StackTest, Clear) {
    Stack s;
    s.push("1");
    s.push("2");
    s.clear();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, BinarySerializationEmpty) {
    Stack empty;
    empty.saveBinary("test_stack_empty.bin");
    Stack loaded;
    loaded.loadBinary("test_stack_empty.bin");
    EXPECT_TRUE(loaded.empty());
    EXPECT_EQ(loaded.size(), 0u);
    std::remove("test_stack_empty.bin");
}

TEST(StackTest, LoadIntoNonEmpty) {
    Stack s1;
    s1.push("first");
    s1.push("second");
    s1.saveBinary("test_stack_load.bin");
    
    Stack s2;
    s2.push("junk1");
    s2.push("junk2");
    s2.loadBinary("test_stack_load.bin");
    
    EXPECT_EQ(s2.size(), 2u);
    EXPECT_EQ(s2.top(), "second");
    EXPECT_EQ(s2.pop(), "second");
    EXPECT_EQ(s2.top(), "first");
    std::remove("test_stack_load.bin");
}

TEST(StackTest, LoadNonExistentFile) {
    Stack s;
    EXPECT_THROW(s.loadBinary("non_existent_file.bin"), std::runtime_error);
}

TEST(StackTest, BinarySerialization) {
    Stack s;
    s.push("first");
    s.push("second");
    s.push("third");
    s.saveBinary("test_stack.bin");
    
    Stack s2;
    s2.loadBinary("test_stack.bin");
    
    EXPECT_EQ(s2.size(), 3u);
    EXPECT_EQ(s2.top(), "third");
    EXPECT_EQ(s2.pop(), "third");
    EXPECT_EQ(s2.top(), "second");
    EXPECT_EQ(s2.pop(), "second");
    EXPECT_EQ(s2.top(), "first");
    
    std::remove("test_stack.bin");
}

TEST(StackTest, TextSerialization) {
    Stack s;
    s.push("1");
    s.push("2");
    s.push("3");
    s.saveText("test_stack.txt");
    
    Stack s2;
    s2.loadText("test_stack.txt");
    
    EXPECT_EQ(s2.size(), 3u);
    EXPECT_EQ(s2.top(), "3");
    EXPECT_EQ(s2.pop(), "3");
    EXPECT_EQ(s2.top(), "2");
    std::remove("test_stack.txt");
}

TEST(StackTest, TextLoadNonExistent) {
    Stack s;
    EXPECT_THROW(s.loadText("nonexistent.txt"), std::runtime_error);
}