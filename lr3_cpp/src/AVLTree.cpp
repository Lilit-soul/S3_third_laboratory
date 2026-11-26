#include "AVLTree.hpp"
#include <fstream> 

AVLTree::AVLTree() : root_(nullptr), size_(0) {}

AVLTree::~AVLTree() { clear(); }

AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLTree::Node* AVLTree::balance(Node* n) {
    updateHeight(n);
    int bf = balanceFactor(n);
    if (bf > 1) {
        if (balanceFactor(n->left) < 0) n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1) {
        if (balanceFactor(n->right) > 0) n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

AVLTree::Node* AVLTree::insert(Node* node, int value) {
    if (!node) { ++size_; return new Node(value); }
    if (value < node->value) node->left = insert(node->left, value);
    else if (value > node->value) node->right = insert(node->right, value);
    else return node; // дубликат — не вставляем
    return balance(node);
}

void AVLTree::insert(int value) { root_ = insert(root_, value); }

bool AVLTree::contains(int value) const {
    Node* c = root_;
    while (c) {
        if (value == c->value) return true;
        c = (value < c->value) ? c->left : c->right;
    }
    return false;
}

AVLTree::Node* AVLTree::findMin(Node* node) const {
    while (node && node->left) node = node->left;
    return node;
}

AVLTree::Node* AVLTree::removeNode(Node* node, int value) {
    if (!node) return nullptr;
    if (value < node->value) node->left = removeNode(node->left, value);
    else if (value > node->value) node->right = removeNode(node->right, value);
    else {
        if (!node->left || !node->right) {
            Node* child = node->left ? node->left : node->right;
            delete node;
            --size_;
            return child;
        }
        Node* m = findMin(node->right);
        node->value = m->value;
        node->right = removeNode(node->right, m->value);
    }
    return balance(node);
}

void AVLTree::remove(int value) { root_ = removeNode(root_, value); }

bool AVLTree::checkBalance(Node* n) const {
    if (!n) return true;
    int bf = balanceFactor(n);
    if (bf < -1 || bf > 1) return false;
    return checkBalance(n->left) && checkBalance(n->right);
}

bool AVLTree::isBalanced() const noexcept {
    return checkBalance(root_);
}


void AVLTree::inorderRec(Node* node, std::vector<int>& out) const {
    if (!node) return;
    inorderRec(node->left, out);
    out.push_back(node->value);
    inorderRec(node->right, out);
}

void AVLTree::preorderRec(Node* node, std::vector<int>& out) const {
    if (!node) return;
    out.push_back(node->value);
    preorderRec(node->left, out);
    preorderRec(node->right, out);
}

void AVLTree::postorderRec(Node* node, std::vector<int>& out) const {
    if (!node) return;
    postorderRec(node->left, out);
    postorderRec(node->right, out);
    out.push_back(node->value);
}

std::vector<int> AVLTree::inorder() const {
    std::vector<int> out;
    inorderRec(root_, out);
    return out;
}

std::vector<int> AVLTree::preorder() const {
    std::vector<int> out;
    preorderRec(root_, out);
    return out;
}

std::vector<int> AVLTree::postorder() const {
    std::vector<int> out;
    postorderRec(root_, out);
    return out;
}

int AVLTree::min() const {
    if (!root_) throw std::out_of_range("min on empty tree");
    Node* c = root_;
    while (c->left) c = c->left;
    return c->value;
}

int AVLTree::max() const {
    if (!root_) throw std::out_of_range("max on empty tree");
    Node* c = root_;
    while (c->right) c = c->right;
    return c->value;
}

void AVLTree::clearRec(Node* node) noexcept {
    if (!node) return;
    clearRec(node->left);
    clearRec(node->right);
    delete node;
}

void AVLTree::clear() noexcept {
    clearRec(root_);
    root_ = nullptr;
    size_ = 0;
}

void AVLTree::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    
    if (!out) throw std::runtime_error("Cannot open file");
    
    std::vector<int> elements = inorder();
    std::size_t count = elements.size();
    
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    for (int val : elements) {
        out.write(reinterpret_cast<const char*>(&val), sizeof(val));
    }
}

void AVLTree::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    
    if (!in) throw std::runtime_error("Cannot open file");
    clear();
    std::size_t count = 0;
    
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count)))
        throw std::runtime_error("Corrupted file: header");
    
    for (std::size_t i = 0; i < count; ++i) {
        int val = 0;
        if (!in.read(reinterpret_cast<char*>(&val), sizeof(val)))
            throw std::runtime_error("Corrupted file: data");
        insert(val);
    }
}

void AVLTree::saveText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    std::vector<int> elements = inorder();
    out << elements.size() << "\n";
    for (int val : elements) {
        out << val << "\n";
    }
}

void AVLTree::loadText(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw std::runtime_error("Cannot open file for reading");
    clear();
    std::size_t count = 0;
    if (!(in >> count)) throw std::runtime_error("Corrupted file: header");
    for (std::size_t i = 0; i < count; ++i) {
        int val = 0;
        if (!(in >> val)) throw std::runtime_error("Corrupted file: data");
        insert(val);
    }
}