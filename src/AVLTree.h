
#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "NetworkEvent.h"
#include <iostream>
#include <algorithm>

class AVLTree {
private:
    struct Node {
        NetworkEvent event;
        Node* left;
        Node* right;
        int height;

        Node(NetworkEvent e) {
            event = e;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };

    Node* root = nullptr;
    int rotationCount = 0;

    int getHeight(Node* node) {
        return node ? node->height : 0;
    }

    int getBalance(Node* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    void updateHeight(Node* node) {
        node->height = 1 + std::max(
            getHeight(node->left),
            getHeight(node->right)
        );
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        rotationCount++;
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        updateHeight(x);
        updateHeight(y);

        rotationCount++;
        return y;
    }

    Node* insertNode(Node* node, NetworkEvent event) {
        if (!node)
            return new Node(event);

        if (event.eventID < node->event.eventID)
            node->left = insertNode(node->left, event);
        else if (event.eventID > node->event.eventID)
            node->right = insertNode(node->right, event);
        else
            return node;

        // A leaf may have been deleted by the recursive call.
        // Stop here before accessing its height or child pointers.
        if (!node)
            return nullptr;

        updateHeight(node);

        int balance = getBalance(node);

        // Left Left
        if (balance > 1 && event.eventID < node->left->event.eventID)
            return rotateRight(node);

        // Right Right
        if (balance < -1 && event.eventID > node->right->event.eventID)
            return rotateLeft(node);

        // Left Right
        if (balance > 1 && event.eventID > node->left->event.eventID) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Right Left
        if (balance < -1 && event.eventID < node->right->event.eventID) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node* findNode(Node* node, int id) {
        if (!node || node->event.eventID == id)
            return node;

        if (id < node->event.eventID)
            return findNode(node->left, id);

        return findNode(node->right, id);
    }

    Node* minimumNode(Node* node) {
        while (node->left)
            node = node->left;

        return node;
    }

    Node* deleteNode(Node* node, int id) {
        if (!node)
            return nullptr;

        if (id < node->event.eventID) {
            node->left = deleteNode(node->left, id);
        }
        else if (id > node->event.eventID) {
            node->right = deleteNode(node->right, id);
        }
        else {
            if (!node->left || !node->right) {
                Node* child = node->left ? node->left : node->right;

                if (!child) {
                    delete node;
                    return nullptr;
                }

                Node* oldNode = node;
                node = child;
                delete oldNode;
            }
            else {
                Node* successor = minimumNode(node->right);
                node->event = successor->event;
                node->right = deleteNode(
                    node->right, successor->event.eventID
                );
            }
        }

        updateHeight(node);

        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0)
            return rotateRight(node);

        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0)
            return rotateLeft(node);

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    void findHighest(Node* node, NetworkEvent& result, bool& found) {
        if (!node)
            return;

        if (!found || node->event.severity > result.severity) {
            result = node->event;
            found = true;
        }

        findHighest(node->left, result, found);
        findHighest(node->right, result, found);
    }

    void clear(Node* node) {
        if (!node)
            return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

    int countNodes(Node* node) {
        if (!node)
            return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

public:
    ~AVLTree() {
        clear(root);
    }

    bool insert(NetworkEvent event) {
        if (findNode(root, event.eventID))
            return false;

        root = insertNode(root, event);
        return true;
    }
    bool insertUnique(NetworkEvent event) {
        root = insertNode(root, event);
    return true;
    }
    bool search(int id, NetworkEvent& result) {
        Node* node = findNode(root, id);

        if (!node)
            return false;

        result = node->event;
        return true;
    }

    bool updateSeverity(int id, int severity) {
        if (severity < 0 || severity > 10)
            return false;

        Node* node = findNode(root, id);

        if (!node)
            return false;

        node->event.severity = severity;
        return true;
    }

    bool remove(int id) {
        if (!findNode(root, id))
            return false;

        root = deleteNode(root, id);
        return true;
    }

    bool getHighestPriority(NetworkEvent& result) {
        bool found = false;
        findHighest(root, result, found);
        return found;
    }

    int getRotationCount() {
        return rotationCount;
    }

    int getSize() {
        return countNodes(root);
    }
};

#endif
