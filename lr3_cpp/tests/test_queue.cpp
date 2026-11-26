#include <gtest/gtest.h>
#include "Queue.hpp"
#include <stdexcept>
#include <string>
#include <cstdio>

TEST(QueueTest, EmptyOnCreate) {
    Queue q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0u);
}

TEST(QueueTest, CtorWithCapacity) {
    Queue q(10);
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, PushAndFront) {
    Queue q;
    q.push("1");
    q.push("2");
    EXPECT_EQ(q.size(), 2u);
    EXPECT_EQ(q.front(), "1");
    const Queue& cq = q;
    EXPECT_EQ(cq.front(), "1");
}

TEST(QueueTest, PopReturnsValue) {
    Queue q;
    q.push("10");
    q.push("20");
    EXPECT_EQ(q.pop(), "10");
    EXPECT_EQ(q.size(), 1u);
    EXPECT_EQ(q.front(), "20");
}

TEST(QueueTest, ExceptionsOnEmpty) {
    Queue q;
    EXPECT_THROW(q.pop(), std::out_of_range);
    EXPECT_THROW(q.front(), std::out_of_range);
    const Queue& cq = q;
    EXPECT_THROW(cq.front(), std::out_of_range);
}

TEST(QueueTest, GrowAndWrapAround) {
    Queue q(2);
    q.push("1");
    q.push("2");
    q.pop();
    q.push("3");
    q.push("4");
    EXPECT_EQ(q.size(), 3u);
    EXPECT_EQ(q.front(), "2");
    EXPECT_EQ(q.pop(), "2");
    EXPECT_EQ(q.pop(), "3");
    EXPECT_EQ(q.pop(), "4");
}

TEST(QueueTest, Clear) {
    Queue q;
    q.push("1");
    q.clear();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, DuplicateValues) {
    Queue q;
    q.push("A");
    q.push("B");
    q.push("A");
    EXPECT_EQ(q.size(), 3u);
    EXPECT_EQ(q.pop(), "A");
    EXPECT_EQ(q.pop(), "B");
    EXPECT_EQ(q.pop(), "A");
}

TEST(QueueTest, BinarySerializationEmpty) {
    Queue empty;
    empty.saveBinary("test_queue_empty.bin");
    Queue loaded;
    loaded.loadBinary("test_queue_empty.bin");
    EXPECT_TRUE(loaded.empty());
    EXPECT_EQ(loaded.size(), 0u);
    std::remove("test_queue_empty.bin");
}

TEST(QueueTest, LoadIntoNonEmpty) {
    Queue q1;
    q1.push("first");
    q1.push("second");
    q1.push("third");
    q1.saveBinary("test_queue_load.bin");
    
    Queue q2;
    q2.push("junk1");
    q2.push("junk2");
    q2.loadBinary("test_queue_load.bin");
    
    EXPECT_EQ(q2.size(), 3u);
    EXPECT_EQ(q2.front(), "first");
    EXPECT_EQ(q2.pop(), "first");
    EXPECT_EQ(q2.pop(), "second");
    EXPECT_EQ(q2.pop(), "third");
    
    std::remove("test_queue_load.bin");
}

TEST(QueueTest, LoadNonExistentFile) {
    Queue q;
    EXPECT_THROW(q.loadBinary("non_existent_file.bin"), std::runtime_error);
}

TEST(QueueTest, EmptyAndLongStrings) {
    Queue q;
    q.push("");
    q.push("non-empty");
    std::string longStr(1000, 'x');
    q.push(longStr);
    q.saveBinary("test_queue_strings.bin");
    
    Queue q2;
    q2.loadBinary("test_queue_strings.bin");
    
    EXPECT_EQ(q2.size(), 3u);
    EXPECT_EQ(q2.pop(), "");
    EXPECT_EQ(q2.pop(), "non-empty");
    EXPECT_EQ(q2.pop(), longStr);
    
    std::remove("test_queue_strings.bin");
}

TEST(QueueTest, BinarySerializationAfterWrapAround) {
    Queue q(2);
    q.push("1");
    q.push("2");
    q.pop(); 
    q.push("3");
    q.push("4"); 
    q.saveBinary("test_queue_wrap.bin");
    
    Queue q2;
    q2.loadBinary("test_queue_wrap.bin");
    
    EXPECT_EQ(q2.size(), 3u);
    EXPECT_EQ(q2.pop(), "2");
    EXPECT_EQ(q2.pop(), "3");
    EXPECT_EQ(q2.pop(), "4");
    
    std::remove("test_queue_wrap.bin");
}

TEST(QueueTest, BinarySerialization) {
    Queue q;
    q.push("A");
    q.push("B");
    q.push("C");
    q.push("D");
    q.push("E");
    q.saveBinary("test_queue.bin");
    
    Queue q2;
    q2.loadBinary("test_queue.bin");
    
    EXPECT_EQ(q2.size(), 5u);
    EXPECT_EQ(q2.pop(), "A");
    EXPECT_EQ(q2.pop(), "B");
    EXPECT_EQ(q2.pop(), "C");
    EXPECT_EQ(q2.pop(), "D");
    EXPECT_EQ(q2.pop(), "E");
    
    std::remove("test_queue.bin");
}

TEST(QueueTest, TextSerialization) {
    Queue q;
    q.push("A");
    q.push("B");
    q.push("C");
    q.saveText("test_queue.txt");
    
    Queue q2;
    q2.loadText("test_queue.txt");
    
    EXPECT_EQ(q2.size(), 3u);
    EXPECT_EQ(q2.pop(), "A");
    EXPECT_EQ(q2.pop(), "B");
    EXPECT_EQ(q2.pop(), "C");
    std::remove("test_queue.txt");
}

TEST(QueueTest, TextLoadNonExistent) {
    Queue q;
    EXPECT_THROW(q.loadText("nonexistent.txt"), std::runtime_error);
}