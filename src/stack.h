#ifndef STACK_H
#define STACK_H

#include "candidate.h"
#include <string>

enum ActionType {
    ACTION_NONE = 0,
    ACTION_ADD,
    ACTION_UPDATE,
    ACTION_DELETE
};

struct ActionRecord {
    ActionType type;
    Candidate before;
    Candidate after;
    std::string note;
};

struct ActionStack {
    ActionRecord* items;
    int top;
    int capacity;
};

void initStack(ActionStack& st, int capacity = 100);
bool isStackEmpty(const ActionStack& st);
bool isStackFull(const ActionStack& st);
bool pushStack(ActionStack& st, const ActionRecord& rec);
bool popStack(ActionStack& st, ActionRecord& out);
bool peekStack(const ActionStack& st, ActionRecord& out);
void clearStack(ActionStack& st);
int stackSize(const ActionStack& st);
const char* actionTypeName(ActionType t);

#endif
