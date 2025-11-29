#include "linkedlist.hpp"
#include <gtest/gtest.h>

TEST(LinkedListTests, testAppend) {
    LinkedList l;
    l.append(130);
    l.append(80);
    l.append(400);
    EXPECT_EQ(l.getTailItem(), 400);
}

TEST(LinkedListTests, testRemoveEnd) {
    LinkedList l;
    l.append(130);
    l.append(80);
    l.append(400);
    l.removeEnd();
    EXPECT_EQ(l.getTailItem(), 80);
}

TEST(LinkedListTests, testPrepend) {
    LinkedList l;
    l.prepend(130);
    l.prepend(80);
    l.prepend(400);
    EXPECT_EQ(l.getHeadItem(), 400);
}

TEST(LinkedListTests, testSize) {
    LinkedList l;
    l.append(80);
    l.append(50);
    l.append(48);
    EXPECT_EQ(l.size(), 3);
}

TEST(LinkedListTests, testContains) {
    LinkedList l;
    l.append(80);
    l.append(50);
    l.append(48);
    EXPECT_TRUE(l.contains(50));
}

TEST(LinkedListTests, testInsert) {
    LinkedList l;
    l.append(3);
    EXPECT_TRUE(l.contains(3));
}

TEST(LinkedListTests, testDeletion) {
    LinkedList l;
    l.append(5);
    l.deleteNode(0);
    EXPECT_FALSE(l.contains(5));
}

TEST(LinkedListTests, testGetByIndex) {
    LinkedList l;
    l.append(10);
    l.append(4);
    l.append(8);
    EXPECT_EQ(l.get(2)->item, 8);
}

TEST(LinkedListTests, testPrintList) {
    LinkedList l;
    l.append(10);
    l.append(4);
    l.append(8);
    l.append(6);
    l.append(7);
    l.append(1);
    l.append(100);
    l.printList();
}
