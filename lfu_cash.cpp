#include "lfu_cache.h"
#include <iostream>

using namespace std;

void initLFU(LFUCache& cache, int cap) {
    cache.capacity = cap;
    cache.minFreq = 0;
    cache.keyMap.clear();
    cache.freqMap.clear();
}

int lfuGet(LFUCache& cache, int key) {
    if (cache.keyMap.find(key) == cache.keyMap.end())
        return -1;

    auto it = cache.keyMap[key];
    int value = it->value;
    int freq  = it->freq;

    cache.freqMap[freq].erase(it);

    if (cache.freqMap[freq].empty()) {
        cache.freqMap.erase(freq);
        if (cache.minFreq == freq)
            cache.minFreq++;
    }

    freq++;
    cache.freqMap[freq].push_front({key, value, freq});
    cache.keyMap[key] = cache.freqMap[freq].begin();

    return value;
}

void lfuSet(LFUCache& cache, int key, int value) {
    if (cache.capacity == 0) return;

    if (cache.keyMap.find(key) != cache.keyMap.end()) {
        auto it = cache.keyMap[key];
        int freq = it->freq;

        cache.freqMap[freq].erase(it);
        if (cache.freqMap[freq].empty()) {
            cache.freqMap.erase(freq);
            if (cache.minFreq == freq)
                cache.minFreq++;
        }

        freq++;
        cache.freqMap[freq].push_front({key, value, freq});
        cache.keyMap[key] = cache.freqMap[freq].begin();
        return;
    }

    if (cache.keyMap.size() == cache.capacity) {
        auto& lst = cache.freqMap[cache.minFreq];
        LFUEntry victim = lst.back();

        cache.keyMap.erase(victim.key);
        lst.pop_back();

        if (lst.empty())
            cache.freqMap.erase(cache.minFreq);
    }

    cache.minFreq = 1;
    cache.freqMap[1].push_front({key, value, 1});
    cache.keyMap[key] = cache.freqMap[1].begin();
}

static int safeInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1024, '\n');
        cout << "Введите целое число: ";
    }
    return x;
}

int main() {

    cout << "Введите емкость кэша: ";
    int cap = safeInt();

    if (cap <= 0) {
        cout << "Ошибка: емкость должна быть > 0\n";
        return;
    }

    LFUCache cache;
    initLFU(cache, cap);

    cout << "Введите количество команд: ";
    int Q = safeInt();

    cout << "Команды: SET или GET k\n";

    for (int i = 0; i < Q; i++) {
        string cmd;
        cin >> cmd;

        if (cmd == "SET") {
            int k, v;
            cin >> k >> v;
            lfuSet(cache, k, v);
        }
        else if (cmd == "GET") {
            int k;
            cin >> k;
            cout << lfuGet(cache, k) << endl;
        }
        else {
            cout << "Неизвестная команда\n";
        }
    }
}