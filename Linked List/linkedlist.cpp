#include "linkedlist.hpp"
#include <iostream>

LinkedList::LinkedList() : head(nullptr), tail(nullptr), count(0) {}

void LinkedList::append(int item) {
    Node* newNode = new Node();
    newNode->item = item;

    if (count == 0) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    count += 1;
}

void LinkedList::prepend(int item) {
    Node* newNode = new Node();
    newNode->item = item;

    if (count == 0) { 
        head = newNode;
        tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    count += 1;
}

Node* LinkedList::removeEnd() {
    if (count == 0) { return nullptr; }

    Node* temp = tail;
    if (count == 1) {
        head = nullptr;
        tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = nullptr;
        temp->prev = nullptr;
    }
    count -= 1;
    return temp;
}

Node* LinkedList::removeFront() {
    if (count == 0) { return nullptr; }
    Node* temp = head;
    if (count == 1) {
        head = nullptr;
        tail = nullptr;
    } else {
        head = head->next;
        temp->next = nullptr;
        head->prev = nullptr;
    }
    count -= 1;
    return temp;
}

Node* LinkedList::deleteNode(int index) {
    if (index < 0 || index >= count) { return nullptr; }
    if (index == 0) { return removeFront(); }
    if (index == count) { return removeEnd(); }

    Node* temp = get(index);

    temp->next->prev = temp->prev;
    temp->prev->next = temp->next;
    temp->next = nullptr;
    temp->prev = nullptr;

    count -= 1;
    return temp;
}

bool LinkedList::insert(int index, int item) {
    if (index < 0 || index >= count) { return false; }
    if (index == 0) { prepend(item); }
    if (index == count) { append(item); }

    Node* newNode = new Node();
    newNode->item = item;

    Node* before = get(index - 1);
    Node* after = get(index + 1);
    newNode->prev = before;
    newNode->next = after;
    
    after->prev = newNode;
    before->next = newNode;
    count += 1;

    // successful insert?
    return true;
}

int LinkedList::size() {
    return count;
}

void LinkedList::printList() {
    auto temp = this->head;
    for (int i = 0; i < count; ++i) {
        std::cout << temp->item << ", ";
        temp = temp->next;
    }
}

Node* LinkedList::get(int index) {
    if (index < 0 || index >= count) { return nullptr; }

    auto temp = head;
    if (index < count / 2) {
        for (int i = 0; i < index; i++) {
            temp = temp->next;
        }
    } else {
        temp = tail;
        for (int i = this->count - 1; i > index; i--) {
            temp = temp->prev;
        }
    }
    return temp;
}

bool LinkedList::contains(int item) {
    auto temp = head;
    for (int i = 0; i < count; i++) {
        if (temp->item == item) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

int LinkedList::getTailItem() {
    return tail->item;
}

int LinkedList::getHeadItem() {
    return head->item;
}
