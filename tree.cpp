#include "tree.h"
#include <cstring>
#include <stdexcept>
#include <fstream>

RBTree::RBTree() : root(nullptr), nil(nullptr) {
    name[0] = '\0';
    create();
}

RBTree::~RBTree() {
    destroy();
}

void RBTree::setName(const char* n) {
    strcpy(name, n);
}

const char* RBTree::getName() const {
    return name;
}

void RBTree::create() {
    nil = new TNode(0);
    nil->color = BLACK;
    nil->left = nullptr;
    nil->right = nullptr;
    nil->parent = nullptr;
    
    root = nil;
}

void RBTree::destroy() {
    freeTree(root);
    delete nil;
    root = nullptr;
    nil = nullptr;
}

TNode* RBTree::createNode(int key) {
    TNode* newNode = new TNode(key);
    newNode->color = RED;
    newNode->left = nil;
    newNode->right = nil;
    newNode->parent = nil;
    return newNode;
}

TNode* RBTree::searchNode(TNode* node, int key) {
    if (node == nil || key == node->key) {
        return node;
    }

    if (key < node->key) {
        return searchNode(node->left, key);
    } else {
        return searchNode(node->right, key);
    }
}

bool RBTree::search(int key) {
    TNode* result = searchNode(root, key);
    return result != nil;
}

void RBTree::leftRotate(TNode* x) {
    TNode* y = x->right;
    x->right = y->left;

    if (y->left != nil) {
        y->left->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == nil) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

void RBTree::rightRotate(TNode* y) {
    TNode* x = y->left;
    y->left = x->right;

    if (x->right != nil) {
        x->right->parent = y;
    }

    x->parent = y->parent;

    if (y->parent == nil) {
        root = x;
    } else if (y == y->parent->right) {
        y->parent->right = x;
    } else {
        y->parent->left = x;
    }

    x->right = y;
    y->parent = x;
}

void RBTree::insertFixup(TNode* z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            TNode* y = z->parent->parent->right;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        } else {
            TNode* y = z->parent->parent->left;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

void RBTree::insert(int key) {
    TNode* z = createNode(key);
    TNode* y = nil;
    TNode* x = root;

    while (x != nil) {
        y = x;
        if (z->key < x->key) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    z->parent = y;
    if (y == nil) {
        root = z;
    } else if (z->key < y->key) {
        y->left = z;
    } else {
        y->right = z;
    }

    z->left = nil;
    z->right = nil;
    z->color = RED;

    insertFixup(z);
}

TNode* RBTree::minimum(TNode* x) {
    while (x->left != nil) {
        x = x->left;
    }
    return x;
}

void RBTree::deleteFixup(TNode* x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            TNode* w = x->parent->right;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        } else {
            TNode* w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

bool RBTree::remove(int key) {
    TNode* z = searchNode(root, key);
    if (z == nil) {
        return false;
    }

    TNode* y = z;
    TNode* x;
    Color yOriginalColor = y->color;

    if (z->left == nil) {
        x = z->right;
        if (z->parent == nil) {
            root = x;
        } else if (z == z->parent->left) {
            z->parent->left = x;
        } else {
            z->parent->right = x;
        }
        x->parent = z->parent;
    } else if (z->right == nil) {
        x = z->left;
        if (z->parent == nil) {
            root = x;
        } else if (z == z->parent->left) {
            z->parent->left = x;
        } else {
            z->parent->right = x;
        }
        x->parent = z->parent;
    } else {
        y = minimum(z->right);
        yOriginalColor = y->color;
        x = y->right;

        if (y->parent == z) {
            x->parent = y;
        } else {
            if (y->parent == nil) {
                root = x;
            } else if (y == y->parent->left) {
                y->parent->left = x;
            } else {
                y->parent->right = x;
            }
            x->parent = y->parent;
            y->right = z->right;
            y->right->parent = y;
        }

        if (z->parent == nil) {
            root = y;
        } else if (z == z->parent->left) {
            z->parent->left = y;
        } else {
            z->parent->right = y;
        }
        y->parent = z->parent;

        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    if (yOriginalColor == BLACK) {
        deleteFixup(x);
    }

    delete z;
    return true;
}

int RBTree::getRoot() const {
    if (root == nil) {
        throw runtime_error("Дерево пустое");
    }
    return root->key;
}

void RBTree::printHorizontal(TNode* node, int level) const {
    if (node != nil) {
        printHorizontal(node->right, level + 1);
        
        for (int i = 0; i < level; i++) {
            cout << "    ";
        }
        
        string color = (node->color == RED) ? "R" : "B";
        cout << node->key << "(" << color << ")" << endl;
        
        printHorizontal(node->left, level + 1);
    }
}

void RBTree::print() const {
    if (root == nil) {
        cout << "Красно-черное дерево '" << name << "' пустое" << endl;
        return;
    }

    cout << "Красно-черное дерево '" << name << "' (корень: " << root->key;
    string color = (root->color == RED) ? "R" : "B";
    cout << "(" << color << ")):" << endl;
    cout << " (R - красный, B - черный)" << endl;
    printHorizontal(root, 0);
}

void RBTree::saveNodes(TNode* node, ofstream& file) const {
    if (node != nil) {
        saveNodes(node->left, file);
        file << node->key << " ";
        saveNodes(node->right, file);
    }
}

void RBTree::countNodes(TNode* node, int& count) const {
    if (node != nil) {
        countNodes(node->left, count);
        count++;
        countNodes(node->right, count);
    }
}

void RBTree::save(ofstream& file) const {
    int count = 0;
    countNodes(root, count);
    file << count << " ";
    
    saveNodes(root, file);
}

void RBTree::load(ifstream& file) {
    int count;
    file >> count;
    
    // Очистка дерева
    destroy();
    create();
    
    for (int i = 0; i < count; i++) {
        int value;
        file >> value;
        insert(value);
    }
}

void RBTree::freeTree(TNode* node) {
    if (node != nil) {
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }
}
