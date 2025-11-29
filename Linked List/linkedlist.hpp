#ifndef LINKEDLIST_H
#define LINKEDLIST_H

struct Node {
    int item;
    Node* prev;
    Node* next;
};

class LinkedList {
    private:
        Node* head;
        Node* tail;
        int count;
    public:
        // constructor
        LinkedList();

        // insertion
        void append(int item);
        void prepend(int item);
        bool insert(int index, int item);

        // deletion
        Node* removeFront();
        Node* removeEnd();
        Node* deleteNode(int index);

        // utility
        int size();
        bool contains(int item);
        Node* get(int index);
        void printList();
        int getTailItem();
        int getHeadItem();
};
#endif
