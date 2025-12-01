#include "linkedlist.hpp"
#include <iostream>
#include <stdexcept>

LinkedList::LinkedList() : head(nullptr), tail(nullptr), count(0) {}
LinkedList::~LinkedList() { clear(); }

bool LinkedList::append(int item) {
    Node* newNode = new Node(item);

    if (count == 0) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    count += 1;
    return true;
}

bool LinkedList::prepend(int item) {
    Node* newNode = new Node(item);

    if (count == 0) { 
        head = newNode;
        tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    count += 1;
    return true;
}

int LinkedList::removeEnd() {
    if (count == 0) { throw std::out_of_range("index out of range"); }

    Node* temp = tail;
    int val = temp->item;

    if (count == 1) {
        head = nullptr;
        tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = nullptr;
        temp->prev = nullptr;
    }
    delete(temp);
    count -= 1;
    return val;
}

int LinkedList::removeFront() {
    if (count == 0) { throw std::out_of_range("index out of range"); }

    Node* temp = head;
    int val = temp->item;

    if (count == 1) {
        head = nullptr;
        tail = nullptr;
    } else {
        head = head->next;
        temp->next = nullptr;
        head->prev = nullptr;
    }
    delete(temp);
    count -= 1;
    return val;
}

int LinkedList::deleteNode(int index) {
    if (index < 0 || index >= count) { throw std::out_of_range("index out of range"); }
    if (index == 0) { return removeFront(); }
    if (index == count - 1) { return removeEnd(); }

    Node* temp = getNode(index);
    int val = temp->item;

    temp->next->prev = temp->prev;
    temp->prev->next = temp->next;
    temp->next = nullptr;
    temp->prev = nullptr;

    delete(temp);
    count -= 1;
    return val;
}

bool LinkedList::insert(int index, int item) {
    if (index < 0 || index > count) { return false; }
    if (index == 0) { return prepend(item); }
    if (index == count) { return append(item); }

    Node* newNode = new Node(item);

    Node* before = getNode(index - 1);
    Node* after = getNode(index);
    newNode->prev = before;
    newNode->next = after;
    
    after->prev = newNode;
    before->next = newNode;
    count += 1;

    // successful insert?
    return true;
}

int LinkedList::size() const {
    return count;
}

void LinkedList::printList() const {
    auto temp = this->head;
    for (int i = 0; i < count; ++i) {
        std::cout << temp->item << ", ";
        temp = temp->next;
    }
}

int LinkedList::at(int index) const {
    return getNode(index)->item;
}

bool LinkedList::contains(int item) const {
    auto temp = head;
    for (int i = 0; i < count; i++) {
        if (temp->item == item) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

int LinkedList::back() const {
    if (isEmpty()) { throw std::out_of_range("index out of range"); }
    return tail->item;
}

int LinkedList::front() const {
    if (isEmpty()) { throw std::out_of_range("index out of range"); }
    return head->item;
}

bool LinkedList::isEmpty() const {
    return size() == 0;
}

LinkedList::Node* LinkedList::getNode(int index) const {
    if (index < 0 || index >= count) { throw std::out_of_range("index out of range"); }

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

void LinkedList::clear() {
    for (int i = 0; i < count; i++) {
        auto next = head->next;
        delete(head);
        head = next;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}
