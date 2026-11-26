#pragma once
#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <vector>

class AVLTree {
private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        int height;
        Node(int v) : value(v), left(nullptr), right(nullptr), height(1) {}
    };
    Node* root_;
    std::size_t size_;

    int height(Node* n) const { return n ? n->height : 0; }
    int balanceFactor(Node* n) const { return n ? height(n->left) - height(n->right) : 0; }
    void updateHeight(Node* n) { n->height = 1 + std::max(height(n->left), height(n->right)); }

    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);
    Node* balance(Node* n);

    Node* insert(Node* node, int value);
    Node* removeNode(Node* node, int value);
    Node* findMin(Node* node) const;
    bool checkBalance(Node* n) const;
    void clearRec(Node* node) noexcept;

    // Приватные методы для обходов
    void inorderRec(Node* node, std::vector<int>& out) const;
    void preorderRec(Node* node, std::vector<int>& out) const;
    void postorderRec(Node* node, std::vector<int>& out) const;

public:
    AVLTree();
    ~AVLTree();
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(int value);
    bool contains(int value) const;
    void remove(int value);

    std::vector<int> inorder() const; 
    std::vector<int> preorder() const; 
    std::vector<int> postorder() const; 
    int min() const;  
    int max() const; 

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    int height() const noexcept { return height(root_); }
    bool isBalanced() const noexcept;
    void clear() noexcept;

    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    void saveText(const std::string& filename) const;
    void loadText(const std::string& filename);
};