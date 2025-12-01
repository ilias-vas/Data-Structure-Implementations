#ifndef LINKEDLIST_H
#define LINKEDLIST_H


class LinkedList {
    private:
        struct Node {
            int item;
            Node* prev;
            Node* next;
            Node(int v) : item(v), prev(nullptr), next(nullptr) {}
        };

        Node* head;
        Node* tail;
        int count;
        Node* getNode(int index) const;
    public:
        // constructor & destructor
        LinkedList();
        ~LinkedList();

        // insertion
        bool append(int item);
        bool prepend(int item);
        bool insert(int index, int item);

        // deletion
        int removeFront();
        int removeEnd();
        int deleteNode(int index);

        // utility
        int size() const;
        bool isEmpty() const;
        bool contains(int item) const;
        int at(int index) const;
        void printList() const;
        int front() const;
        int back() const;
        void clear();
};
#endif
