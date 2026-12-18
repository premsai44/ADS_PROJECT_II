#ifndef ALERT_SEARCH_TREE_H
#define ALERT_SEARCH_TREE_H

#include "Alert.h"

struct BSTNode {
    Alert data;
    BSTNode* left;
    BSTNode* right;
};

class AlertSearchTree {
private:
    BSTNode* root;
    int count;

    BSTNode* insertNode(BSTNode* node, const Alert& alert, bool& inserted);
    BSTNode* searchNode(BSTNode* node, int id) const;
    BSTNode* findMinNode(BSTNode* node) const;
    BSTNode* removeNode(BSTNode* node, int id, bool& removed);
    void inorderDisplay(BSTNode* node) const;
    void destroyTree(BSTNode* node);

public:
    AlertSearchTree();
    ~AlertSearchTree();

    bool insert(const Alert& alert);
    bool search(int id, Alert& outAlert) const;
    bool updateStatus(int id, const std::string& newStatus);
    bool remove(int id);
    void displayInOrder() const;
    bool isEmpty() const;
    int getCount() const;
};

#endif
