#pragma once

#include <algorithm>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

// Generic self-balancing (AVL) binary search tree.
//
// T is the stored value type. Key is the ordering key extracted from T via
// KeyExtractor (a functor: `const Key& operator()(const T&) const`, or
// returning by value). Compare orders two Keys (default std::less<Key>), so
// the same tree works for any T with a comparable key, not just Course.
// Guarantees O(log n) worst-case insert/search via height-balanced rotations.
template <typename T, typename Key, typename KeyExtractor, typename Compare = std::less<Key>>
class BST
{
public:
    BST() = default;
    ~BST() { deleteSubtree(root); }

    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;

    BST(BST &&other) noexcept : root(other.root) { other.root = nullptr; }
    BST &operator=(BST &&other) noexcept
    {
        if (this != &other)
        {
            deleteSubtree(root);
            root = other.root;
            other.root = nullptr;
        }
        return *this;
    }

    void insert(T value) { root = addNode(std::move(value), root); }

    // Returns all values in ascending key order.
    std::vector<T> getAllInOrder() const
    {
        std::vector<T> out;
        inOrder(root, out);
        return out;
    }

    // Returns the matching value, or std::nullopt if not found.
    std::optional<T> find(const Key &key) const
    {
        Node *node = root;
        while (node != nullptr)
        {
            const Key &nodeKey = keyExtractor(node->value);
            if (compare(key, nodeKey))
            {
                node = node->left;
            }
            else if (compare(nodeKey, key))
            {
                node = node->right;
            }
            else
            {
                return node->value;
            }
        }
        return std::nullopt;
    }

private:
    struct Node
    {
        T value;
        Node *left = nullptr;
        Node *right = nullptr;
        int height = 1;

        Node(T aValue) : value(std::move(aValue)) {}
    };

    Node *root = nullptr;
    KeyExtractor keyExtractor{};
    Compare compare{};

    void deleteSubtree(Node *node)
    {
        if (node != nullptr)
        {
            deleteSubtree(node->left);
            deleteSubtree(node->right);
            delete node;
        }
    }

    void inOrder(Node *node, std::vector<T> &out) const
    {
        if (node != nullptr)
        {
            inOrder(node->left, out);
            out.push_back(node->value);
            inOrder(node->right, out);
        }
    }

    static int heightOf(Node *node) { return node == nullptr ? 0 : node->height; }

    static void updateHeight(Node *node)
    {
        node->height = 1 + std::max(heightOf(node->left), heightOf(node->right));
    }

    static int balanceOf(Node *node)
    {
        return node == nullptr ? 0 : heightOf(node->left) - heightOf(node->right);
    }

    static Node *rotateLeft(Node *node)
    {
        Node *newRoot = node->right;
        node->right = newRoot->left;
        newRoot->left = node;
        updateHeight(node);
        updateHeight(newRoot);
        return newRoot;
    }

    static Node *rotateRight(Node *node)
    {
        Node *newRoot = node->left;
        node->left = newRoot->right;
        newRoot->right = node;
        updateHeight(node);
        updateHeight(newRoot);
        return newRoot;
    }

    static Node *rebalance(Node *node)
    {
        updateHeight(node);
        int balance = balanceOf(node);

        // Left-heavy
        if (balance > 1)
        {
            if (balanceOf(node->left) < 0)
            {
                node->left = rotateLeft(node->left); // left-right case
            }
            return rotateRight(node); // left-left case
        }

        // Right-heavy
        if (balance < -1)
        {
            if (balanceOf(node->right) > 0)
            {
                node->right = rotateRight(node->right); // right-left case
            }
            return rotateLeft(node); // right-right case
        }

        return node;
    }

    Node *addNode(T value, Node *node)
    {
        if (node == nullptr)
        {
            return new Node(std::move(value));
        }

        const Key &newKey = keyExtractor(value);
        const Key &nodeKey = keyExtractor(node->value);

        if (compare(newKey, nodeKey))
        {
            node->left = addNode(std::move(value), node->left);
        }
        else
        {
            node->right = addNode(std::move(value), node->right);
        }

        return rebalance(node);
    }
};
