#include <iostream>
#include <string>
#include "massive.h"
using namespace std;

int findChar(Massive& chars, char c) {
    for (int i = 0; i < chars.size; i++) {
        if (chars.data[i][0] == c)
            return i;
    }
    return -1;
}

void addCount(int*& counts, int& countSize, int value) {
    int* newArr = new int[countSize + 1];

    for (int i = 0; i < countSize; i++)
        newArr[i] = counts[i];

    newArr[countSize] = value;

    delete[] counts;
    counts = newArr;
    countSize++;
}


void gistogram() {
    string s;

    cin.ignore();
    getline(cin, s);

    Massive chars;
    initM(chars);

    int* counts = nullptr;
    int countSize = 0;


    for (char c : s) {
        if (c == ' ' || c == '\n') continue;

        int pos = findChar(chars, c);
        if (pos == -1) {
            AddEnd(chars, string(1, c));
            addCount(counts, countSize, 1);
        } else {
            counts[pos]++;
        }
    }

    int maxh = 0;
    for (int i = 0; i < countSize; i++) {
        if (counts[i] > maxh) maxh = counts[i];
    }

    for (int h = maxh; h > 0; h--) {
        for (int i = 0; i < countSize; i++) {
            int val = counts[i];
            cout << (counts[i] >= h ? '#' : ' ');
        }
        cout << endl;
    }

    for (int i = 0; i < chars.size; i++)
        cout << chars.data[i];
    cout << endl;

    FreeMassive(chars);
    delete[] counts;
}

int main() {
    
    cout << "Введите текст: ";
    
    gistogram();

    return 0;
}