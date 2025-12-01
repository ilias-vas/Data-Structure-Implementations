#include "bst.hpp"
#include <iostream>

BST::Node* BST::insert(BST::Node* root, int item) {
    if (root == nullptr) { return new Node(item); }

    if (item < root->item) {
        root->left = insert(root->left, item);
    } else {
        root->right = insert(root->right, item);
    }
    return root;
}

BST::Node* BST::search_tree(BST::Node* root, int item) {
    if (root == nullptr) { return nullptr; }
    if (root->item == item) { return root; } 

    if (item < root->item) {
        return search_tree(root->left, item);
    } else {
        return search_tree(root->right, item);
    }
}

BST::Node* BST::find_min(BST::Node* root) {
    if (root == nullptr) { return nullptr; }
    auto min = root;

    while (min->left != nullptr) {
        min = min->left;
    }
    return min;
}

BST::Node* BST::find_max(BST::Node* root) {
    if (root == nullptr) { return nullptr; }
    auto max = root;

    while (max->right != nullptr) {
        max = max->right;
    }
    return max;
}

void BST::traverse_inorder(BST::Node* root) {
    if (root == nullptr) { return; }
    traverse_inorder(root->left);
    std::cout << root->item << " ";
    traverse_inorder(root->right);
}

void BST::traverse_preorder(BST::Node* root) {
    if (root == nullptr) { return; }
    std::cout << root->item << " ";
    traverse_preorder(root->left);
    traverse_preorder(root->right);
}


void BST::traverse_postorder(BST::Node* root) {
    if (root == nullptr) { return; }
    traverse_postorder(root->left);
    traverse_postorder(root->right);
    std::cout << root->item << " ";
}

BST::Node* BST::deleteNode(BST::Node* root, int item) {
    if (root == nullptr) { return root; }

    if (item < root->item) {
        root->left = deleteNode(root->left, item);
    } else if (item > root->item) {
        root->right = deleteNode(root->right, item);
    } else {
        if (root->left == nullptr) {
            auto temp = root->right;
            delete(root);
            return temp;
        }
        if (root->right == nullptr) {
            auto temp = root->left;
            delete(root);
            return temp;
        }

        auto successor = getInorderSuccessor(root);
        root->item = successor->item;
        root->right = deleteNode(root->right, successor->item);
    }
    return root;
}

BST::Node* BST::getInorderSuccessor(BST::Node* curr) {
    curr = curr->right;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}
