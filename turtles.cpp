#include <iostream>
#include "turtle.h"

using namespace std;

void initTurtles(TurtleArray& arr) {
    arr.data = nullptr;
    arr.size = 0;
}

void addTurtle(TurtleArray& arr, int before, int after) {
    Turtle* newArr = new Turtle[arr.size + 1];

    for (int i = 0; i < arr.size; i++)
        newArr[i] = arr.data[i];

    newArr[arr.size] = {before, after};

    delete[] arr.data;
    arr.data = newArr;
    arr.size++;
}

Turtle getTurtle(const TurtleArray& arr, int index) {
    return arr.data[index];
}

void freeTurtles(TurtleArray& arr) {
    delete[] arr.data;
    arr.data = nullptr;
    arr.size = 0;
}

int turtles() {
    int n;
    cout << "Введите число черепах: ";
    cin >> n;

    TurtleArray arr;
    initTurtles(arr);

    for (int i = 0; i < n; i++) {
        int ai, bi;
        cin >> ai >> bi;
        addTurtle(arr, ai, bi);
    }

    int trueCount = 0;

    for (int i = 0; i < arr.size; i++) {
        Turtle t = getTurtle(arr, i);
        if (t.a + t.b == n - 1)
            trueCount++;
    }

    freeTurtles(arr);
    return trueCount;
}

int main() {
    int result = turtles();
    cout << "Количество правдивых черепах: " << result << endl;
    return 0;
}