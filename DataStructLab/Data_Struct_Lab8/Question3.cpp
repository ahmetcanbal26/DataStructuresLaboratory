#include <iostream>
using namespace std;

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;
};
int height(Node* node) {
    if (node == NULL)
        return 0;
    return node->height;
}
void update(Node* node) {
    if (node == NULL)
 return;
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);

    if (leftHeight > rightHeight)
        node->height = leftHeight + 1;
    else
        node->height = rightHeight + 1;
}
int balance(Node* node) {
    if (node == NULL)
        return 0;

    return height(node->left) - height(node->right);
}
void refresh(Node* node) {
    if (node == NULL)
        return;

    refresh(node->left);
    refresh(node->right);

    update(node);
}

bool balanced(Node* node) {
    if (node == NULL)
        return true;

    int bf = balance(node);

    if (bf < -1 || bf > 1)
        return false;

    return balanced(node->left) && balanced(node->right);
}

void destroy(Node* node) {
    if (node == NULL)
        return;

    destroy(node->left);
    destroy(node->right);

    delete node;
}

Node* createNode(int key) {
    Node* newNode = new Node;

    newNode->key = key;
    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;
  return newNode;
}

Node* rotateRight(Node* n) {
    Node* newRoot = n->left;
    Node* middle = newRoot->right;

    newRoot->right = n;
    n->left = middle;

    update(n);
    update(newRoot);
  return newRoot;
}

Node* rotateLeft(Node* n) {
    Node* newRoot = n->right;
    Node* middle = newRoot->left;

    newRoot->left = n;
    n->right = middle;

    update(n);
    update(newRoot);
  return newRoot;
}

Node* rebalance(Node* n) {
    if (n == NULL)
  return NULL;

    update(n);
    int bf = balance(n);

    // LL Case
    if (bf > 1 && balance(n->left) >= 0)
        return rotateRight(n);

    // LR Case
    if (bf > 1 && balance(n->left) < 0) {
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    // RR Case
    if (bf < -1 && balance(n->right) <= 0)
        return rotateLeft(n);

    // RL Case
    if (bf < -1 && balance(n->right) > 0) {
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
 return n;
}
Node* insert(Node* n, int key) {
    if (n == NULL)
  return createNode(key);

    if (key < n->key)
        n->left = insert(n->left, key);

    else if (key > n->key)
        n->right = insert(n->right, key);

    else
 return n;
 return rebalance(n);
}
Node* minNode(Node* n) {
    while (n->left != NULL)
        n = n->left;

 return n;
}
Node* erase(Node* n, int key) {
    if (n == NULL)
 return NULL;

    if (key < n->key)
        n->left = erase(n->left, key);

    else if (key > n->key)
        n->right = erase(n->right, key);

    else {
        if (n->left == NULL) {
            Node* temp = n->right;
            delete n;
 return temp;
        }

        else if (n->right == NULL) {
            Node* temp = n->left;
            delete n;
 return temp;
        }
        Node* temp = minNode(n->right);
        n->key = temp->key;

        n->right = erase(n->right, temp->key);
    }
 return rebalance(n);
}
void inorder(Node* node) {
    if (node == NULL)
 return;

    inorder(node->left);
    cout << node->key << " ";
    inorder(node->right);
}

void printTree(Node* root) {
    cout << "Inorder: ";

    if (root == NULL)
        cout << "Empty";
    else
        inorder(root);

    cout << endl;

    if (root == NULL)
        cout << "Root: nullptr" << endl;
    else
        cout << "Root: " << root->key << endl;

    cout << "Balanced: " << boolalpha
        << balanced(root) << endl;

    cout << "------------------------" << endl;
}

int main() {

    Node* root = NULL;

    int values[] = { 30, 20, 40, 10, 25, 50, 5 };
    for (int i = 0; i < 7; i++) {
        root = insert(root, values[i]);
    }

    cout << "Initial Tree:" << endl;
    printTree(root);

    cout << "Insert 25 (duplicatedd):" << endl;
    root = insert(root, 25);
    printTree(root);
    cout << "Delete 50:" << endl;
    root = erase(root, 50);
    printTree(root);


    cout << "Delete 30:" << endl;
    root = erase(root, 30);
    printTree(root);

    cout << "Delete 10:" << endl;
    root = erase(root, 10);
    printTree(root);
    cout << "Delete 99 (missing):" << endl;
    root = erase(root, 99);
    printTree(root);

 
    cout << "Delete 20:" << endl;
    root = erase(root, 20);
    printTree(root);
    cout << "Delete 5, 40, 25:" << endl;

    root = erase(root, 5);
    root = erase(root, 40);
    root = erase(root, 25);
    printTree(root);

    destroy(root);
    cout << "\nAdditional Test:" << endl;
    root = NULL;

    int values2[] = { 40, 20, 60, 50, 70 };

    for (int i = 0; i < 5; i++) {
        root = insert(root, values2[i]);
    }
    cout << "Before deleting 20:" << endl;
    printTree(root);
    root = erase(root, 20);

    cout << "After deleting 20:" << endl;
    printTree(root);

    destroy(root);

    cout << "\nEmpty Tree Test:" << endl;

    root = NULL;
    root = erase(root, 10);
    printTree(root);
    destroy(root);
    return 0;
}