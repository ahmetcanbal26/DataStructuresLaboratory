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

    if (bf > 1 && balance(n->left) >= 0)
        return rotateRight(n);

    if (bf > 1 && balance(n->left) < 0) {
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1 && balance(n->right) <= 0)
        return rotateLeft(n);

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

void inorder(Node* node) {
    if (node == NULL)
        return;
    inorder(node->left);
    cout << node->key << " ";
    inorder(node->right);
}
void test(int arr[], int size) {
    Node* root = NULL;

    for (int i = 0; i < size; i++) {
        root = insert(root, arr[i]);
        cout << "After inserting " << arr[i] << ": ";
        if (balanced(root))
            cout << "Balanced" << endl;
        else
            cout << "Not Balanced" << endl;
    }

    cout << "Root: " << root->key << endl;

    cout << "Inorder: ";
    inorder(root);

    cout << endl << endl;

    destroy(root);
}

int main() {

    int arr1[] = { 60, 40, 20 };
    int arr2[] = { 20, 40, 60 };
    int arr3[] = { 60, 20, 40 };
    int arr4[] = { 20, 60, 40 };

    cout << "Test 1: 60, 40, 20" << endl;
    test(arr1, 3);

    cout << "Test 2: 20, 40, 60" << endl;
    test(arr2, 3);

    cout << "Test 3: 60, 20, 40" << endl;
    test(arr3, 3);

    cout << "Test 4: 20, 60, 40" << endl;
    test(arr4, 3);

    return 0;
}