#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Massive {
    string* data; //указание на динамический массив
    int size;   //размер
};

void initM(Massive& m);

void AddEnd(Massive& m, string value);
void AddAt(Massive& m, int index, string value);

void RemoveAt(Massive& m, int index);
void SetAt(Massive& m, int index, string value);

string GetAt(Massive& m, int index);
int Length(Massive& m);
void Print(Massive& m);

void FreeMassive(Massive& m);
