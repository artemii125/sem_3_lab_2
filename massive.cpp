#include "massive.h"

void initM(Massive& m) {
    m.data = nullptr;
    m.size = 0;
}

void AddEnd(Massive& m, string value) {
    string* newData = new string[m.size + 1];
    for (int i = 0; i < m.size; i++)
        newData[i] = m.data[i];

    newData[m.size] = value;
    delete[] m.data;
    m.data = newData;
    m.size++;
}

void AddAt(Massive& m, int index, string value) {
    if (index < 0 || index > m.size) {
        cout << "Неверный индекс\n";
        return;
    }

    string* newData = new string[m.size + 1];

    for (int i = 0; i < index; i++)
        newData[i] = m.data[i];

    newData[index] = value;

    for (int i = index; i < m.size; i++)
        newData[i + 1] = m.data[i];

    delete[] m.data;
    m.data = newData;
    m.size++;
}

void RemoveAt(Massive& m, int index) {
    if (index < 0 || index >= m.size) {
        cout << "Неверный индекс\n";
        return;
    }

    string* newData = new string[m.size - 1];
    for (int i = 0, j = 0; i < m.size; i++) {
        if (i != index)
            newData[j++] = m.data[i];
    }

    delete[] m.data;
    m.data = newData;
    m.size--;
}

void SetAt(Massive& m, int index, string value) {
    if (index < 0 || index >= m.size) {
        cout << "Неверный индекс\n";
        return;
    }
    m.data[index] = value;
}

string GetAt(Massive& m, int index) {
    if (index < 0 || index >= m.size) {
        cout << "Неверный индекс\n";
        return "";
    }
    return m.data[index];
}

int Length(Massive& m) {
    return m.size;
}

void Print(Massive& m) {
    cout << "Массив: ";
    for (int i = 0; i < m.size; i++)
        cout << m.data[i] << " ";
    cout << endl;
}

void FreeMassive(Massive& m) {
    delete[] m.data;
    m.data = nullptr;
    m.size = 0;
}