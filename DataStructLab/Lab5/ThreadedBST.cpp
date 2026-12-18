#include "ThreadedBST.h"

///-----------------------------------------------
/// Erases all nodes in the tree
/// 
void ThreadedBST::eraseTreeNodes(BSTNode* node) {
	BSTNode *curr = this->min();

	while (curr != NULL){
		BSTNode *n = this->next(curr);
		delete curr;
		curr = n;
	} // end-while
	
} //end-eraseTreeNodes

///-----------------------------------------------
/// Adds a given key to the BST
/// 
void ThreadedBST::add(int key) {
    BSTNode* newNode=new BSTNode(key);

    if (root==NULL) {
        root=newNode;
        return;
    }

    BSTNode* curr=root;
    BSTNode* parent=NULL;

    while (curr!=NULL) {

        if (key==curr->key) {
            delete newNode;
            return;
        }

        parent=curr;

        if (key<curr->key) {

            if (curr->leftLinkType == CHILD)
                curr=curr->left;
            else
                break;
        } else {

            if (curr->rightLinkType == CHILD)
                curr=curr->right;
            else
                break;
        }
    }

    if (key < parent->key) {

        newNode->left=parent->left;
        newNode->right=parent;

        parent->left=newNode;
        parent->leftLinkType=CHILD;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;

        parent->right = newNode;
        parent->rightLinkType = CHILD;

    }
} // end-add

///-----------------------------------------------
/// Removes a given key from the BST (if it exists)
/// 
void ThreadedBST::remove(int key) {
    BSTNode* node = find(key);

    if (node == NULL)
        return;

    // If the node has two children it replaces its key with its inorder successor..

    if (node->leftLinkType == CHILD && node->rightLinkType == CHILD) {

        BSTNode* successor = next(node);

        node->key=successor->key;

        node=successor;
    }
    BSTNode* parent = NULL;
    BSTNode* curr = root;
    while (curr != NULL && curr != node) {
        parent = curr;

        if (node->key < curr->key) {

            if (curr->leftLinkType == CHILD)
                curr = curr->left;
            else
                break;
        }else {

        if (curr->rightLinkType == CHILD)
              curr = curr->right;
          else
                break;
    }
    }

    BSTNode* predecessor = previous(node);
    BSTNode* successor = next(node);

    bool hasLeft = (node->leftLinkType == CHILD);
    bool hasRight = (node->rightLinkType == CHILD);

    BSTNode* child = NULL;

    if (hasLeft)
        child = node->left;
    else if (hasRight)
        child = node->right;


    if (!hasLeft && !hasRight) {

        if (parent == NULL) {
            root = NULL;
        }
        else if (parent->left == node) {

            parent->left = predecessor;
            parent->leftLinkType = THREAD;

        }
        else {

            parent->right = successor;
            parent->rightLinkType = THREAD;
     }
    }

    // Case 2:only a left child

    else if (hasLeft && !hasRight) {

        BSTNode* temp = child;

        while (temp->rightLinkType == CHILD)
            temp = temp->right;

        temp->right = successor;
        temp->rightLinkType = THREAD;

        if (parent == NULL)
            root = child;
        else if (parent->left == node)
            parent->left = child;
        else
            parent->right = child;

    }

    // Case 3: only a right child

    else if (!hasLeft && hasRight) {

        BSTNode* temp = child;

        while (temp->leftLinkType == CHILD)
            temp = temp->left;

        temp->left = predecessor;
        temp->leftLinkType = THREAD;

        if (parent == NULL)
            root = child;
        else if (parent->left == node)
            parent->left = child;
        else
            parent->right = child;

    }
    if (predecessor != NULL &&
        predecessor->rightLinkType == THREAD) {

        predecessor->right = successor;
    }

    if (successor != NULL &&
        successor->leftLinkType == THREAD) {

        successor->left = predecessor;
    }

    delete node;
} // end-remove

///-----------------------------------------------
/// Searches a given key in the ThreadedBST
/// Return a pointer to the node that holds the key
/// If the key is not found, return NULL
/// 
BSTNode *ThreadedBST::find(int key) {
    BSTNode* curr = root;

    while (curr != NULL) {

        if (key == curr->key)
            return curr;
        if (key < curr->key) {
            if (curr->leftLinkType == THREAD)
                return NULL;
          curr = curr->left;
        }
        else {

            if (curr->rightLinkType == THREAD)
                return NULL;

            curr = curr->right;
        }
    }

    return NULL;
} // end-find

///-----------------------------------------------
/// Returns the minimum key in the ThreadedBST
/// Return a pointer to the node that holds the key
/// If the key is not found, return NULL
/// 
BSTNode* ThreadedBST::min() {
    if (root == NULL)
        return NULL;

    BSTNode* curr = root;

    while (curr->leftLinkType == CHILD)
        curr = curr->left;

    return curr;
} // end-min

///-----------------------------------------------
/// Returns the maximum key in the ThreadedBST
/// Return a pointer to the node that holds the key
/// If the key is not found, return NULL
/// 
BSTNode* ThreadedBST::max() {
    if (root == NULL)
        return NULL;

    BSTNode* curr = root;

    while (curr->rightLinkType == CHILD)
        curr = curr->right;

    return curr;
} // end-max

///-----------------------------------------------
/// Given a valid pointer to a node in ThreadedBST,
/// returns a pointer to the node that contains the inorder predecessor
/// If the inorder predecessor does not exist, returns NULL
/// 
BSTNode* ThreadedBST::previous(BSTNode* node) {
    if(node == NULL)
        return NULL;

    if (node->leftLinkType == THREAD)
        return node->left;

    BSTNode* curr = node->left;

    while (curr->rightLinkType == CHILD)
        curr = curr->right;

    return curr;
} // end-previous

///-----------------------------------------------
/// Given a valid pointer to a node in the ThreadedBST,
/// returns a pointer to the node that contains the inorder successor
/// If the inorder successor does not exist, returns NULL
/// 
BSTNode* ThreadedBST::next(BSTNode* node) {
    if (node == NULL)
        return NULL;
    if (node->rightLinkType == THREAD)
        return node->right;
    BSTNode* curr = node->right;
    while (curr->leftLinkType == CHILD)
        curr = curr->left;

    return curr;
} // end-next