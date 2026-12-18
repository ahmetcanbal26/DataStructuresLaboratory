#include <iostream>
using namespace std;
struct Node {
    int key;
    int height;
    Node* left;
    Node* right;
};

int height(Node* node) {
    if (node==NULL)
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
    Node* node = new Node;
    node->key = key;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void printTree(Node* node) {
    if (node == NULL)
        return;
    printTree(node->left);

    cout << "Node " << node->key
        << " -> height: " << height(node)
        << ", BF: " << balance(node) << endl;
    printTree(node->right);
}

int main() {
    Node* A = createNode(30);

    A->left = createNode(20);
    A->right = createNode(40);
    A->left->left = createNode(10);

    Node* B = createNode(30);

    B->left = createNode(20);
    B->right = createNode(40);
    B->left->left = createNode(10);
    B->left->left->left = createNode(5);

    refresh(A);
    refresh(B);

    cout << boolalpha;

    cout << balanced(A) << endl;
    cout << balanced(B) << endl;

    cout << "\nTree A:" << endl;
    printTree(A);

    cout << "\nTree B:" << endl;
    printTree(B);

    destroy(A);
    destroy(B);

    return 0;
}
