#include <iostream>
#include <sstream>
#include "stack.h" 

using namespace std;

int baseBall(Stack& st, const string& op) {

    if (op == "C") {
        Pop(st);
    }
    else if (op == "D") {
        if (!Empty(st)) {
            int x = Peek(st);
            Push(st, x * 2);
        }
    }
    else if (op == "+") {
        if (st.top_idx >= 1) {
            int a = st.data[st.top_idx];
            int b = st.data[st.top_idx - 1];
            Push(st, a + b);
        }
    }
    else {  
        int val = stoi(op);
        Push(st, val);
    }

    int sum = 0;
    for (int i = 0; i <= st.top_idx; i++)
        sum += st.data[i];

    return sum;
}

int main() {
    setlocale(LC_ALL, "Russian");

    Stack st;
    initSt(st);

    cout << "Введите операции: " << endl;

    string line;
    getline(cin, line);

    stringstream ss(line);
    string op;

    int result = 0;

    while (ss >> op) {
        result = baseBall(st, op);
        if (result == -1) {
            cout << "Завершение.\n";
            return 0;
        }
    }

    cout << "Итоговая сумма очков: " << result << endl;
    
    return 0;
}
