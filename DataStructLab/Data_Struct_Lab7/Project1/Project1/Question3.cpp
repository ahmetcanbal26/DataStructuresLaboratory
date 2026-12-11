#include <iostream>
#include <string>

using namespace std;

struct Node {
    string city;
    int hour;
    Node* left;
    Node* right;
};

Node* createNode(const string& city, int hour) {
    Node* newNode = new Node;
    newNode->city = city;
    newNode->hour = hour;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

Node* insertNode(Node* root, const string& city, int hour) {
    if (root == nullptr) {
        return createNode(city, hour);
    }

    if (hour < root->hour) {
        root->left = insertNode(root->left, city, hour);
    }
    else if (hour > root->hour) {
        root->right = insertNode(root->right, city, hour);
    }

    return root;
}
void printRoadmapHelper(Node* root, bool& isFirst) {
    if (root == nullptr) {
        return;
    }

    printRoadmapHelper(root->right,isFirst);

    if (!isFirst) {
        cout << " -> ";
    }
    cout <<root->city;
    isFirst = false;

    printRoadmapHelper(root->left, isFirst);
}

void printRoadmap(Node* root) {
    bool isFirst = true;
    printRoadmapHelper(root, isFirst);
    cout << endl;
}

void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    // Input1
    Node* root1 = nullptr;
    root1 = insertNode(root1, "Bucharest", 5);
    root1 = insertNode(root1, "Fagaras", 7);
    root1 = insertNode(root1, "Vaslui", 8);
    root1 = insertNode(root1, "Urziceni", 6);
    root1 = insertNode(root1, "Pitesti", 3);
    root1 = insertNode(root1, "Sibiu", 4);
    root1 = insertNode(root1, "Rimnicu-Vilcea", 2);

    cout << "Output1:" << endl;
    printRoadmap(root1);
    Node* root2 = nullptr;
    root2 = insertNode(root2, "Bucharest", 5);
    root2 = insertNode(root2, "Fagaras", 7);
    root2 = insertNode(root2, "Vaslui", 8);
    root2 = insertNode(root2, "Neamt", 9);

    cout << "\nOutput2:"<< endl;
    printRoadmap(root2);

    freeTree(root1);
    freeTree(root2);

    return 0;
}