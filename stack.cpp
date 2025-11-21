#include "stack.h"
#include <iostream>

using namespace std;

void initSt(Stack& st) {
    st.top_idx = -1;
}

bool Empty(const Stack& st) {
    return st.top_idx == -1;
}

void Push(Stack& st, int value) {
    if (st.top_idx < CAPAC - 1) {
        st.data[++st.top_idx] = value;
    }
}

void Pop(Stack& st) {
    if (!Empty(st)) {
        st.top_idx--;
    }
}

int Peek(Stack& st) {
    if (Empty(st)) return 0;
    return st.data[st.top_idx];
}