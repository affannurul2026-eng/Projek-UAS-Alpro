#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "candidate.h"

struct Node {
    Candidate data;
    Node* next;
    Node(const Candidate& c) : data(c), next(nullptr) {}
};

struct LinkedList {
    Node* head;
    LinkedList() : head(nullptr) {}
};

void initList(LinkedList& list);
bool isEmpty(const LinkedList& list);
int countNodes(const LinkedList& list);
Node* findById(LinkedList& list, const std::string& id);
const Node* findByIdConst(const LinkedList& list, const std::string& id);
bool insertBack(LinkedList& list, const Candidate& c);
bool insertFront(LinkedList& list, const Candidate& c);
bool updateById(LinkedList& list, const std::string& id, const Candidate& updated);
bool deleteById(LinkedList& list, const std::string& id);
void clearList(LinkedList& list);
void displayList(const LinkedList& list);

#endif
