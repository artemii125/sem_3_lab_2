#include <iostream>

using namespace std;

const int CAPAC = 500;

struct Stack {
    int data[CAPAC];
    int top_idx;
};

void initSt(Stack& st);
bool Empty(const Stack& st);
void Push(Stack& st, int key);
void Pop(Stack& st);
int Peek(Stack& st);
void FreeStack(Stack& st);
