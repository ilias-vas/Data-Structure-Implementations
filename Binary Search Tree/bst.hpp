#ifndef BST_H
#define BST_H
class BST {
    public:
        struct Node {
            int item;
            Node* left;
            Node* right;
            Node(int v) : item(v), left(nullptr), right(nullptr) {}
        };

        Node* insert(Node* root, int item);
        Node* search_tree(Node* root, int item);
        Node* find_min(Node* root);
        Node* find_max(Node* root);
        void traverse_inorder(Node* root);
        void traverse_preorder(Node* root);
        void traverse_postorder(Node* root);
        Node* deleteNode(Node* root, int item);
        Node* getInorderSuccessor(Node* curr);
};
#endif


