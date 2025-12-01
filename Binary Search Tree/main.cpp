#include "bst.hpp"
#include <gtest/gtest.h>
#include <sstream>
#include <iostream>

// helper to build a standard test tree
static BST::Node* buildStandardTree(BST& tree) {
    BST::Node* root = nullptr;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int v : values) {
        root = tree.insert(root, v);
    }
    return root;
}

template <typename Fn>
static std::string captureCout(Fn&& f) {
    std::stringstream buffer;
    std::streambuf* oldBuf = std::cout.rdbuf(buffer.rdbuf());
    f();
    std::cout.rdbuf(oldBuf);
    return buffer.str();
}

TEST(BSTTests, InsertBuildsCorrectShape) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->item, 50);

    ASSERT_NE(root->left, nullptr);
    EXPECT_EQ(root->left->item, 30);

    ASSERT_NE(root->right, nullptr);
    EXPECT_EQ(root->right->item, 70);

    ASSERT_NE(root->left->left, nullptr);
    EXPECT_EQ(root->left->left->item, 20);

    ASSERT_NE(root->left->right, nullptr);
    EXPECT_EQ(root->left->right->item, 40);

    ASSERT_NE(root->right->left, nullptr);
    EXPECT_EQ(root->right->left->item, 60);

    ASSERT_NE(root->right->right, nullptr);
    EXPECT_EQ(root->right->right->item, 80);
}

TEST(BSTTests, SearchTreeFindsExistingAndReturnsNullForMissing) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    BST::Node* found = tree.search_tree(root, 40);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->item, 40);

    BST::Node* missing = tree.search_tree(root, 999);
    EXPECT_EQ(missing, nullptr);
}

TEST(BSTTests, FindMinAndMaxOnNonEmptyTree) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    BST::Node* minNode = tree.find_min(root);
    ASSERT_NE(minNode, nullptr);
    EXPECT_EQ(minNode->item, 20);

    BST::Node* maxNode = tree.find_max(root);
    ASSERT_NE(maxNode, nullptr);
    EXPECT_EQ(maxNode->item, 80);
}

TEST(BSTTests, FindMinAndMaxOnEmptyTreeReturnNull) {
    BST tree;
    BST::Node* root = nullptr;

    EXPECT_EQ(tree.find_min(root), nullptr);
    EXPECT_EQ(tree.find_max(root), nullptr);
}

TEST(BSTTests, InorderTraversalPrintsSortedOrder) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    std::string out = captureCout([&] {
        tree.traverse_inorder(root);
    });

    EXPECT_EQ(out, "20 30 40 50 60 70 80 ");
}

TEST(BSTTests, PreorderTraversalOrder) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    std::string out = captureCout([&] {
        tree.traverse_preorder(root);
    });

    EXPECT_EQ(out, "50 30 20 40 70 60 80 ");
}

TEST(BSTTests, PostorderTraversalOrder) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    std::string out = captureCout([&] {
        tree.traverse_postorder(root);
    });

    EXPECT_EQ(out, "20 40 30 60 80 70 50 ");
}

TEST(BSTTests, TraversalsHandleNullRootGracefully) {
    BST tree;
    BST::Node* root = nullptr;

    EXPECT_NO_THROW(tree.traverse_inorder(root));
    EXPECT_NO_THROW(tree.traverse_preorder(root));
    EXPECT_NO_THROW(tree.traverse_postorder(root));
}

TEST(BSTTests, DeleteLeafNodeRemovesItAndKeepsOthers) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    root = tree.deleteNode(root, 20);

    EXPECT_EQ(tree.search_tree(root, 20), nullptr);   // gone
    EXPECT_NE(tree.search_tree(root, 30), nullptr);   // still there
    EXPECT_NE(tree.search_tree(root, 40), nullptr);   // still there
}

TEST(BSTTests, DeleteNodeWithOneChildPromotesChild) {
    BST tree;
    BST::Node* root = nullptr;

    int values[] = {50, 60, 65};
    for (int v : values) {
        root = tree.insert(root, v);
    }

    root = tree.deleteNode(root, 60);

    EXPECT_EQ(tree.search_tree(root, 60), nullptr);  // 60 gone

    BST::Node* node50 = tree.search_tree(root, 50);
    ASSERT_NE(node50, nullptr);
    ASSERT_NE(node50->right, nullptr);
    EXPECT_EQ(node50->right->item, 65);
}

TEST(BSTTests, DeleteNodeWithTwoChildrenUsesInorderSuccessor) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    root = tree.deleteNode(root, 50);

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->item, 60);

    EXPECT_EQ(tree.search_tree(root, 50), nullptr);

    int remaining[] = {20, 30, 40, 70, 80};
    for (int v : remaining) {
        EXPECT_NE(tree.search_tree(root, v), nullptr) << "Missing " << v;
    }
}

TEST(BSTTests, GetInorderSuccessorWithinTree) {
    BST tree;
    BST::Node* root = buildStandardTree(tree);

    BST::Node* node50 = tree.search_tree(root, 50);
    ASSERT_NE(node50, nullptr);

    BST::Node* succ50 = tree.getInorderSuccessor(node50);
    ASSERT_NE(succ50, nullptr);
    EXPECT_EQ(succ50->item, 60);

    BST::Node* node80 = tree.search_tree(root, 80);
    ASSERT_NE(node80, nullptr);
    BST::Node* succ80 = tree.getInorderSuccessor(node80);
    EXPECT_EQ(succ80, nullptr);
}
