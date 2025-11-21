#pragma once
using namespace std;

struct Turtle {
    int a; //сколько перед
    int b; //сколько позади
};

struct TurtleArray {
    Turtle* data;
    int size;
};

void initTurtles(TurtleArray& arr);
void addTurtle(TurtleArray& arr, int before, int after);
Turtle getTurtle(const TurtleArray& arr, int index);
void freeTurtles(TurtleArray& arr);
int turtles();
