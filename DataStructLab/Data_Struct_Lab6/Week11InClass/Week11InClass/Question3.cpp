#include <iostream>
#include <queue>
#include <stack>

using namespace std;

struct node {
    int data;
    node* left;
    node* right;
};

// Level-Order Traversal
void LevelOrder(node* root) {
    if (root == NULL)
        return;
    queue<node*>q;
    q.push(root);

    while (!q.empty()) {

        node* current = q.front();
        q.pop();

        cout << current->data << " ";

        if (current->left != NULL)
            q.push(current->left);

        if (current->right != NULL)
            q.push(current->right);
    }
}

// Reverse Level-Order Traversal
void ReverseLevelOrder(node* root) {

    if (root == NULL)
        return;

    queue<node*> q;
    stack<node*> s;

    q.push(root);

    while (!q.empty()) {

        node* current = q.front();
        q.pop();

        s.push(current);

        if (current->right!=NULL)
            q.push(current->right);

        if (current->left!=NULL)
            q.push(current->left);
    }

    while (!s.empty()) {

        cout << s.top()->data << " ";
        s.pop();
    }
}