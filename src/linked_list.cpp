#include "linked_list.h"
#include <iostream>
#include <iomanip>

void initList(LinkedList& list) {
    list.head = nullptr;
}

bool isEmpty(const LinkedList& list) {
    return list.head == nullptr;
}

int countNodes(const LinkedList& list) {
    int count = 0;
    const Node* cur = list.head;
    while (cur != nullptr) {
        count++;
        cur = cur->next;
    }
    return count;
}

Node* findById(LinkedList& list, const std::string& id) {
    Node* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

const Node* findByIdConst(const LinkedList& list, const std::string& id) {
    const Node* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

bool insertBack(LinkedList& list, const Candidate& c) {
    if (findById(list, c.id) != nullptr) {
        return false;
    }
    Node* node = new Node(c);
    if (list.head == nullptr) {
        list.head = node;
        return true;
    }
    Node* cur = list.head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = node;
    return true;
}

bool insertFront(LinkedList& list, const Candidate& c) {
    if (findById(list, c.id) != nullptr) {
        return false;
    }
    Node* node = new Node(c);
    node->next = list.head;
    list.head = node;
    return true;
}

bool updateById(LinkedList& list, const std::string& id, const Candidate& updated) {
    Node* target = findById(list, id);
    if (target == nullptr) {
        return false;
    }
    if (updated.id != id && findById(list, updated.id) != nullptr) {
        return false;
    }
    target->data = updated;
    return true;
}

bool deleteById(LinkedList& list, const std::string& id) {
    Node* cur = list.head;
    Node* prev = nullptr;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            if (prev == nullptr) {
                list.head = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            cur = nullptr;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void clearList(LinkedList& list) {
    Node* cur = list.head;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    list.head = nullptr;
}

void displayList(const LinkedList& list) {
    if (list.head == nullptr) {
        std::cout << "(list kosong)\n";
        return;
    }
    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(20) << "Nama"
              << std::setw(4) << "U"
              << std::setw(4) << "S"
              << std::setw(4) << "V"
              << std::setw(8) << "Wait"
              << std::setw(4) << "N"
              << std::setw(6) << "Res"
              << std::setw(16) << "Status" << "\n";
    const Node* cur = list.head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        std::cout << std::left << std::setw(8) << c.id
                  << std::setw(20) << c.nama_fiktif
                  << std::setw(4) << c.urgency_level
                  << std::setw(4) << c.severity_level
                  << std::setw(4) << c.vulnerability_level
                  << std::setw(8) << static_cast<int>(c.waiting_minutes)
                  << std::setw(4) << c.service_need_level
                  << std::setw(6) << static_cast<int>(c.resource_available_units)
                  << std::setw(16) << c.status << "\n";
        cur = cur->next;
    }
}
