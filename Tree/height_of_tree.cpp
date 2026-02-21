#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;

    Node(int val)
    {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

int height(Node *root)
{
    if (root == nullptr)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return max(leftHeight, rightHeight) + 1;
}

int main()
{
    /*
            10
           / \
          5   2
               \
                8
    */

    Node *root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(2);
    root->right->right = new Node(8);
    cout << "Height of the tree: " << height(root) << endl;

    return 0;
}