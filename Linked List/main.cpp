#include "linkedlist.hpp"
#include <gtest/gtest.h>
#include <sstream>
#include <iostream>

TEST(LinkedListTests, AppendAddsToBackAndUpdatesTail) {
    LinkedList l;
    l.append(130);
    l.append(80);
    l.append(400);

    EXPECT_EQ(l.size(), 3);
    EXPECT_EQ(l.back(), 400);
    EXPECT_EQ(l.front(), 130);  
}

TEST(LinkedListTests, RemoveEndRemovesTailAndReturnsValue) {
    LinkedList l;
    l.append(130);
    l.append(80);
    l.append(400);

    int removed = l.removeEnd();
    EXPECT_EQ(removed, 400);
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.back(), 80);
}

TEST(LinkedListTests, RemoveEndOnSingleElementListLeavesEmpty) {
    LinkedList l;
    l.append(42);

    int removed = l.removeEnd();
    EXPECT_EQ(removed, 42);
    EXPECT_TRUE(l.isEmpty());
}

TEST(LinkedListTests, RemoveEndOnEmptyThrows) {
    LinkedList l;
    EXPECT_THROW(l.removeEnd(), std::out_of_range);
}

TEST(LinkedListTests, PrependAddsToFrontAndUpdatesHead) {
    LinkedList l;
    l.prepend(130);
    l.prepend(80);
    l.prepend(400);

    EXPECT_EQ(l.size(), 3);
    EXPECT_EQ(l.front(), 400);
    EXPECT_EQ(l.back(), 130);
}

TEST(LinkedListTests, RemoveFrontRemovesHeadAndReturnsValue) {
    LinkedList l;
    l.append(10);
    l.append(20);
    l.append(30);

    int removed = l.removeFront();
    EXPECT_EQ(removed, 10);
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.front(), 20);
}

TEST(LinkedListTests, RemoveFrontOnEmptyThrows) {
    LinkedList l;
    EXPECT_THROW(l.removeFront(), std::out_of_range);
}

TEST(LinkedListTests, SizeReflectsNumberOfElements) {
    LinkedList l;
    EXPECT_EQ(l.size(), 0);

    l.append(80);
    l.append(50);
    l.append(48);

    EXPECT_EQ(l.size(), 3);

    l.removeEnd();
    EXPECT_EQ(l.size(), 2);
}

TEST(LinkedListTests, ContainsReturnsTrueWhenItemPresent) {
    LinkedList l;
    l.append(80);
    l.append(50);
    l.append(48);

    EXPECT_TRUE(l.contains(50));
    EXPECT_TRUE(l.contains(80));
    EXPECT_TRUE(l.contains(48));
}

TEST(LinkedListTests, ContainsReturnsFalseWhenItemAbsent) {
    LinkedList l;
    l.append(1);
    l.append(2);
    l.append(3);

    EXPECT_FALSE(l.contains(4));
    EXPECT_FALSE(l.contains(0));
}

TEST(LinkedListTests, InsertAtVariousPositions) {
    LinkedList l;

    EXPECT_TRUE(l.insert(0, 10)); 
    EXPECT_TRUE(l.insert(1, 30));        
    EXPECT_TRUE(l.insert(1, 20));  
    EXPECT_EQ(l.size(), 3);

    EXPECT_EQ(l.front(), 10);
    EXPECT_EQ(l.at(1), 20);
    EXPECT_EQ(l.back(), 30);

    EXPECT_TRUE(l.insert(0, 5));    
    EXPECT_EQ(l.front(), 5);

    EXPECT_TRUE(l.insert(l.size(), 40));
    EXPECT_EQ(l.back(), 40);

    EXPECT_FALSE(l.insert(-1, 999));
    EXPECT_FALSE(l.insert(l.size() + 1, 999));
}

TEST(LinkedListTests, DeleteNodeRemovesCorrectIndex) {
    LinkedList l;
    l.append(10);
    l.append(20);
    l.append(30);
    l.append(40);

    int removed = l.deleteNode(2);
    EXPECT_EQ(removed, 30);
    EXPECT_EQ(l.size(), 3);

    EXPECT_EQ(l.at(0), 10);
    EXPECT_EQ(l.at(1), 20);
    EXPECT_EQ(l.at(2), 40);
    EXPECT_FALSE(l.contains(30));
}

TEST(LinkedListTests, DeleteFirstAndLastViaDeleteNode) {
    LinkedList l;
    l.append(5);
    l.append(10);
    l.append(15);

    int removedFirst = l.deleteNode(0);
    EXPECT_EQ(removedFirst, 5);
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.front(), 10);

    int removedLast = l.deleteNode(l.size() - 1);
    EXPECT_EQ(removedLast, 15);
    EXPECT_EQ(l.size(), 1);
    EXPECT_EQ(l.front(), 10);
    EXPECT_EQ(l.back(), 10);
}

TEST(LinkedListTests, DeleteNodeOutOfRangeThrows) {
    LinkedList l;
    l.append(5);
    l.append(10);

    EXPECT_THROW(l.deleteNode(-1), std::out_of_range);
    EXPECT_THROW(l.deleteNode(2), std::out_of_range);
}

TEST(LinkedListTests, AtReturnsCorrectValuesAndThrowsOutOfRange) {
    LinkedList l;
    l.append(10);
    l.append(4);
    l.append(8);

    EXPECT_EQ(l.at(0), 10);
    EXPECT_EQ(l.at(1), 4);
    EXPECT_EQ(l.at(2), 8);

    EXPECT_THROW(l.at(-1), std::out_of_range);
    EXPECT_THROW(l.at(3), std::out_of_range);
}

TEST(LinkedListTests, BackAndFrontThrowOnEmpty) {
    LinkedList l;
    EXPECT_TRUE(l.isEmpty());
    EXPECT_THROW(l.front(), std::out_of_range);
    EXPECT_THROW(l.back(), std::out_of_range);
}

TEST(LinkedListTests, PrintListOutputsExpectedFormat) {
    LinkedList l;
    l.append(10);
    l.append(4);
    l.append(8);

    std::stringstream buffer;
    std::streambuf* oldBuf = std::cout.rdbuf(buffer.rdbuf());

    l.printList();

    std::cout.rdbuf(oldBuf);

    EXPECT_EQ(buffer.str(), "10, 4, 8, ");
}

TEST(LinkedListTests, ClearCalledInDestructorEmptiesList) {
    LinkedList* l = new LinkedList();
    l->append(1);
    l->append(2);
    l->append(3);
    delete l;
}

