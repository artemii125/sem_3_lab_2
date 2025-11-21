#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
#include <list>
using namespace std;

struct LFUEntry {
    int key;
    int value;
    int freq;
};

struct LFUCache {
    int capacity;
    int minFreq;

    unordered_map<int, list<LFUEntry>::iterator> keyMap;
    unordered_map<int, list<LFUEntry>> freqMap;
};

void lfuMode();
void initLFU(LFUCache& cache, int cap);
int lfuGet(LFUCache& cache, int key);
void lfuSet(LFUCache& cache, int key, int value);