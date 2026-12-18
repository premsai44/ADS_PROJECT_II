#include "AlertSearchTree.h"
#include <iostream>

using namespace std;

AlertSearchTree::AlertSearchTree() {
    root = NULL;
    count = 0;
}

AlertSearchTree::~AlertSearchTree() {
    destroyTree(root);
    root = NULL;
    count = 0;
}

void AlertSearchTree::destroyTree(BSTNode* node) {
    if (node == NULL) {
        return;
    }
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

BSTNode* AlertSearchTree::insertNode(BSTNode* node, const Alert& alert, bool& inserted) {
    if (node == NULL) {
        BSTNode* newNode = new BSTNode;
        newNode->data = alert;
        newNode->left = NULL;
        newNode->right = NULL;
        inserted = true;
        return newNode;
    }

    if (alert.id < node->data.id) {
        node->left = insertNode(node->left, alert, inserted);
    } else if (alert.id > node->data.id) {
        node->right = insertNode(node->right, alert, inserted);
    } else {
        inserted = false;
    }
    return node;
}

BSTNode* AlertSearchTree::searchNode(BSTNode* node, int id) const {
    if (node == NULL) {
        return NULL;
    }
    if (id == node->data.id) {
        return node;
    }
    if (id < node->data.id) {
        return searchNode(node->left, id);
    }
    return searchNode(node->right, id);
}

BSTNode* AlertSearchTree::findMinNode(BSTNode* node) const {
    BSTNode* current = node;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

BSTNode* AlertSearchTree::removeNode(BSTNode* node, int id, bool& removed) {
    if (node == NULL) {
        removed = false;
        return NULL;
    }

    if (id < node->data.id) {
        node->left = removeNode(node->left, id, removed);
    } else if (id > node->data.id) {
        node->right = removeNode(node->right, id, removed);
    } else {
        removed = true;
        if (node->left == NULL && node->right == NULL) {
            delete node;
            return NULL;
        }
        if (node->left == NULL) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == NULL) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        BSTNode* successor = findMinNode(node->right);
        node->data = successor->data;
        bool dummy = false;
        node->right = removeNode(node->right, successor->data.id, dummy);
    }
    return node;
}

void AlertSearchTree::inorderDisplay(BSTNode* node) const {
    if (node == NULL) {
        return;
    }
    inorderDisplay(node->left);
    printAlertRow(node->data);
    inorderDisplay(node->right);
}

bool AlertSearchTree::insert(const Alert& alert) {
    bool inserted = false;
    root = insertNode(root, alert, inserted);
    if (inserted) {
        count++;
    }
    return inserted;
}

bool AlertSearchTree::search(int id, Alert& outAlert) const {
    BSTNode* node = searchNode(root, id);
    if (node == NULL) {
        return false;
    }
    outAlert = node->data;
    return true;
}

bool AlertSearchTree::updateStatus(int id, const string& newStatus) {
    BSTNode* node = searchNode(root, id);
    if (node == NULL) {
        return false;
    }
    node->data.status = newStatus;
    return true;
}

bool AlertSearchTree::remove(int id) {
    bool removed = false;
    root = removeNode(root, id, removed);
    if (removed) {
        count--;
    }
    return removed;
}

void AlertSearchTree::displayInOrder() const {
    if (root == NULL) {
        cout << "Alert search tree is empty.\n";
        return;
    }
    cout << "\n--- Alerts Sorted by ID (BST Inorder Traversal) ---\n";
    printAlertTableHeader();
    inorderDisplay(root);
    cout << "Total Indexed Alerts: " << count << "\n";
}

bool AlertSearchTree::isEmpty() const {
    return count == 0;
}

int AlertSearchTree::getCount() const {
    return count;
}
