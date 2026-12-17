#include "stack.h"

void initStack(ActionStack& st, int capacity) {
    st.capacity = capacity > 0 ? capacity : 100;
    st.items = new ActionRecord[st.capacity];
    st.top = -1;
}

bool isStackEmpty(const ActionStack& st) {
    return st.top < 0;
}

bool isStackFull(const ActionStack& st) {
    return st.top >= st.capacity - 1;
}

bool pushStack(ActionStack& st, const ActionRecord& rec) {
    if (isStackFull(st)) {
        return false;
    }
    st.top++;
    st.items[st.top] = rec;
    return true;
}

bool popStack(ActionStack& st, ActionRecord& out) {
    if (isStackEmpty(st)) {
        return false;
    }
    out = st.items[st.top];
    st.top--;
    return true;
}

bool peekStack(const ActionStack& st, ActionRecord& out) {
    if (isStackEmpty(st)) {
        return false;
    }
    out = st.items[st.top];
    return true;
}

void clearStack(ActionStack& st) {
    if (st.items != nullptr) {
        delete[] st.items;
        st.items = nullptr;
    }
    st.top = -1;
    st.capacity = 0;
}

int stackSize(const ActionStack& st) {
    return st.top + 1;
}

const char* actionTypeName(ActionType t) {
    switch (t) {
        case ACTION_ADD: return "ADD";
        case ACTION_UPDATE: return "UPDATE";
        case ACTION_DELETE: return "DELETE";
        default: return "NONE";
    }
}
