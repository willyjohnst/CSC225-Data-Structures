#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

struct node {
    int data;
    struct node* left, * right;
    node(int value);
};

node::node(int value) {
    data = value;
    left = NULL;
    right = NULL;
}

struct node* insert(node** root, int data) {
    if ((*root) == NULL) return *root = new node(data);

    if (data < (*root)->data) {
        (*root)->left = insert(&(*root)->left, data);
    }
    else {
        (*root)->right = insert(&(*root)->right, data);
    }
    return (*root);
}

void inorder(node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->data << "-->";
        inorder(root->right);
    }
}

int height(node* root) {
    if (root == nullptr) return -1;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return max(leftHeight, rightHeight) + 1;
}

node* search(node* root, int key) {
    if (root == nullptr || root->data == key) return root;

    if (key < root->data) return search(root->left, key);
    if (key > root->data) return search(root->right, key);
}


node* findMin(node* root) {
    while (root->left != nullptr) root = root->left;
    return root;
}

node* findMax(node* root) {
    while (root->right != nullptr) {
        root = root->right;
    }
    return root;
}

node* deleteNode(node* root, int data) {
    if (root == nullptr) return root;

    if (data < root->data) {
        root->left = deleteNode(root->left, data);
    }
    else if (data > root->data) {
        root->right = deleteNode(root->right, data);
    }
    else {
        if (root->left == nullptr) {
            node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            node* temp = root->left;
            delete root;
            return temp;
        }
        node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

bool IsIdenticalBST(node* root0, node* root1) {
    if (root0 == NULL && root1 == NULL) {
        return true;
    }
    if (root0 == NULL || root1 == NULL) {
        return false;
    }

    return (root0->data == root1->data) &&
        IsIdenticalBST(root0->left, root1->left) &&
        IsIdenticalBST(root0->right,root1->right);
}

int main()
{
    node* root0 = NULL;
    node* root1 = NULL;
    int input = 0;
    bool currentBST = true;

    cout << "Press 1 to: Insert a node into a BST:" << endl;
    cout << "Press 2 to: Delete a node from a BST" << endl;
    cout << "Press 3 to: Search for a node according to its key" << endl;
    cout << "Press 4 to: Display a BST" << endl;
    cout << "Press 5 to: Switch to the other BST" << endl;
    cout << "Press 6 to: Check if the two BST are the same" << endl;
    cout << "Press Esc to exit" << endl;

    do
    {
        input = _getch();

        if (input == 49) {
            cout << "Enter value to insert into current BST: ";
            cin >> input;
            if (currentBST) insert(&root0, input);
            else insert(&root1, input);
        }
        else if (input == 50) {
            cout << "Enter value to delete from current BST: ";
            cin >> input;
            if (currentBST) deleteNode(root0, input);
            else deleteNode(root1, input);
        }
        else if (input == 51) {
            cout << "Enter value to search current BST for: ";
            cin >> input;
            if (currentBST) if (search(root0, input)) {
                cout << input << " is present in BST 1" << endl;
            }
            else {
                cout << input << " is not present in BST 1" << endl;
            }
            else if (search(root1, input)) {
                cout << input << " is present in BST 2" << endl;
            }
            else {
                cout << input << " is not present in BST 2" << endl;
            }
        }
        else if (input == 52) {
            if (currentBST) inorder(root0);
            else inorder(root1);
            cout << endl;
        }
        else if (input == 53) {
            currentBST = !currentBST;
        }
        else if (input == 54) {
            if (IsIdenticalBST(root0, root1)) cout << "BST 1 and BST 2 are identical!" << endl;
            else cout << "BST 1 and BST 2 are not identical!" << endl;
        }
    } while (input != 27);
}