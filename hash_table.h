#pragma once
#include <string>
using namespace std;

struct DHashEntry {
    int key;
    bool used;
    bool deleted;
};

struct DoubleHashTable {
    DHashEntry* data;
    int size;
};

void initDoubleHash(DoubleHashTable& ht, int size);
void freeDoubleHash(DoubleHashTable& ht);
bool findDoubleHash(DoubleHashTable& ht, int key);
void insertDoubleHash(DoubleHashTable& ht, int key);
void removeDoubleHash(DoubleHashTable& ht, int key);

struct CuckooHash {
    int* table1;
    int* table2;
    int size;
};

void initCuckooHash(CuckooHash& ht, int size);
void freeCuckooHash(CuckooHash& ht);
bool findCuckooHash(CuckooHash& ht, int key);
void insertCuckooHash(CuckooHash& ht, int key);
void removeCuckooHash(CuckooHash& ht, int key);