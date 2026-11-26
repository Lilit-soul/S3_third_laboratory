#include <gtest/gtest.h>
#include "AVLTree.hpp"
#include <cstdio> 
#include <vector>


TEST(AVLTest, Empty) {
    AVLTree t;
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(t.size(), 0u);
    EXPECT_EQ(t.height(), 0);
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, InsertSingle) {
    AVLTree t;
    t.insert(10);
    EXPECT_EQ(t.size(), 1u);
    EXPECT_EQ(t.height(), 1);
    EXPECT_TRUE(t.contains(10));
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, InsertSortedStaysBalanced) {
    AVLTree t;
    for (int i = 1; i <= 100; ++i) t.insert(i);
    EXPECT_EQ(t.size(), 100u);
    EXPECT_TRUE(t.isBalanced());
    EXPECT_LE(t.height(), 10);
}

TEST(AVLTest, RotateRightCase) {
    AVLTree t;
    t.insert(30); t.insert(20); t.insert(10);  
    EXPECT_TRUE(t.isBalanced());
    EXPECT_EQ(t.height(), 2);
}

TEST(AVLTest, RotateLeftCase) {
    AVLTree t;
    t.insert(10); t.insert(20); t.insert(30);  
    EXPECT_TRUE(t.isBalanced());
    EXPECT_EQ(t.height(), 2);
}

TEST(AVLTest, RotateLRCase) {
    AVLTree t;
    t.insert(30); t.insert(10); t.insert(20);  
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, RotateRLCase) {
    AVLTree t;
    t.insert(10); t.insert(30); t.insert(20);  
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, Contains) {
    AVLTree t;
    for (int i = 0; i < 10; ++i) t.insert(i);
    EXPECT_TRUE(t.contains(5));
    EXPECT_FALSE(t.contains(100));
}

TEST(AVLTest, RemoveLeaf) {
    AVLTree t;
    t.insert(10); t.insert(5); t.insert(15);
    t.remove(5);
    EXPECT_FALSE(t.contains(5));
    EXPECT_EQ(t.size(), 2u);
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, RemoveNodeWithOneChild) {
    AVLTree t;
    t.insert(10); t.insert(5); t.insert(15); t.insert(3);
    t.remove(5);   
    EXPECT_FALSE(t.contains(5));
    EXPECT_TRUE(t.contains(3));
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, RemoveNodeWithTwoChildren) {
    AVLTree t;
    for (int i : {20, 10, 30, 5, 15, 25, 35}) t.insert(i);
    t.remove(20);  
    EXPECT_FALSE(t.contains(20));
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, RemoveNonExistent) {
    AVLTree t;
    t.insert(10);
    t.remove(999);
    EXPECT_EQ(t.size(), 1u);
}

TEST(AVLTest, Clear) {
    AVLTree t;
    for (int i = 0; i < 10; ++i) t.insert(i);
    t.clear();
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(t.height(), 0);
}

TEST(AVLTest, Traversals) {
    AVLTree t;
    t.insert(20); t.insert(10); t.insert(30); t.insert(5); t.insert(15);

    std::vector<int> in = t.inorder();
    ASSERT_EQ(in.size(), 5);
    EXPECT_EQ(in[0], 5);
    EXPECT_EQ(in[1], 10);
    EXPECT_EQ(in[2], 15);
    EXPECT_EQ(in[3], 20);
    EXPECT_EQ(in[4], 30);

    std::vector<int> pre = t.preorder();
    ASSERT_EQ(pre.size(), 5);
    EXPECT_EQ(pre[0], 20);
    EXPECT_EQ(pre[1], 10);
    EXPECT_EQ(pre[2], 5);
    EXPECT_EQ(pre[3], 15);
    EXPECT_EQ(pre[4], 30);

    std::vector<int> post = t.postorder();
    ASSERT_EQ(post.size(), 5);
    EXPECT_EQ(post[4], 20); 
}

TEST(AVLTest, MinMax) {
    AVLTree t;
    EXPECT_THROW(t.min(), std::out_of_range);
    EXPECT_THROW(t.max(), std::out_of_range);

    t.insert(20); t.insert(10); t.insert(30);
    EXPECT_EQ(t.min(), 10);
    EXPECT_EQ(t.max(), 30);
}

TEST(AVLTest, DuplicateInsert) {
    AVLTree t;
    t.insert(10);
    t.insert(10);
    t.insert(10);
    EXPECT_EQ(t.size(), 1u);
    EXPECT_TRUE(t.contains(10));
    EXPECT_TRUE(t.isBalanced());
}

TEST(AVLTest, EmptyTraversals) {
    AVLTree t;
    EXPECT_TRUE(t.inorder().empty());
    EXPECT_TRUE(t.preorder().empty());
    EXPECT_TRUE(t.postorder().empty());
}

TEST(AVLTest, PostorderFull) {
    AVLTree t;
    t.insert(20); t.insert(10); t.insert(30); t.insert(5); t.insert(15);
    std::vector<int> post = t.postorder();
    ASSERT_EQ(post.size(), 5u);
    EXPECT_EQ(post[0], 5);
    EXPECT_EQ(post[1], 15);
    EXPECT_EQ(post[2], 10);
    EXPECT_EQ(post[3], 30);
    EXPECT_EQ(post[4], 20);
}

TEST(AVLTest, BinarySerialization) {
    AVLTree t;
    t.insert(10); t.insert(20); t.insert(5);
    
    t.saveBinary("test_avl.bin");
    
    AVLTree t2;
    t2.loadBinary("test_avl.bin");
    
    EXPECT_EQ(t2.size(), 3u);
    EXPECT_TRUE(t2.contains(10));
    EXPECT_TRUE(t2.contains(20));
    EXPECT_TRUE(t2.contains(5));
    EXPECT_TRUE(t2.isBalanced());
}

TEST(AVLTest, BinarySerializationEmpty) {
    AVLTree empty;
    empty.saveBinary("test_avl_empty.bin");
    AVLTree loaded;
    loaded.loadBinary("test_avl_empty.bin");
    EXPECT_TRUE(loaded.empty());
    EXPECT_EQ(loaded.size(), 0u);
    std::remove("test_avl_empty.bin");
}

TEST(AVLTest, LoadIntoNonEmpty) {
    AVLTree t1;
    t1.insert(10); t1.insert(20); t1.insert(5);
    t1.saveBinary("test_avl_load.bin");
    
    AVLTree t2;
    t2.insert(999);
    t2.insert(888);
    t2.loadBinary("test_avl_load.bin");
    
    EXPECT_EQ(t2.size(), 3u);
    EXPECT_FALSE(t2.contains(999));
    EXPECT_FALSE(t2.contains(888));
    EXPECT_TRUE(t2.contains(10));
    EXPECT_TRUE(t2.contains(20));
    EXPECT_TRUE(t2.contains(5));
    EXPECT_TRUE(t2.isBalanced());
    
    std::remove("test_avl_load.bin");
}

TEST(AVLTest, LoadNonExistentFile) {
    AVLTree t;
    EXPECT_THROW(t.loadBinary("non_existent_file.bin"), std::runtime_error);
}

TEST(AVLTest, TextSerialization) {
    AVLTree t;
    t.insert(10);
    t.insert(5);
    t.insert(15);
    t.saveText("test_avl.txt");
    
    AVLTree t2;
    t2.loadText("test_avl.txt");
    
    EXPECT_EQ(t2.size(), 3u);
    EXPECT_TRUE(t2.contains(10));
    EXPECT_TRUE(t2.contains(5));
    EXPECT_TRUE(t2.contains(15));
    EXPECT_TRUE(t2.isBalanced());
    std::remove("test_avl.txt");
}

TEST(AVLTest, TextLoadNonExistent) {
    AVLTree t;
    EXPECT_THROW(t.loadText("nonexistent.txt"), std::runtime_error);
}