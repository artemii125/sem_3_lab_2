#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct DHEntry {
    string key;
    int value;
    bool occupied;
    bool deleted;
};

struct DoubleHashTable {
    vector<DHEntry> table;
    int size;
};

int dh_hash1(const string& key, int size) {
    int h = 0;
    for (char c : key) h = (h * 31 + c) % size;
    return h;
}

int dh_hash2(const string& key, int size) {
    int h = 0;
    for (char c : key) h = (h * 37 + c) % (size - 1);
    return h + 1;
}

void dh_init(DoubleHashTable& H, int size) {
    H.size = size;
    H.table.resize(size);
    for (int i = 0; i < size; i++) {
        H.table[i].occupied = false;
        H.table[i].deleted = false;
    }
}

void dh_insert(DoubleHashTable& H, const string& key, int val) {
    int idx = dh_hash1(key, H.size);
    int step = dh_hash2(key, H.size);
    int start = idx;

    cout << "ДВОЙНОЕ ХЕШИРОВАНИЕ ВСТАВКА: " << key << "->" << val << endl;

    do {
        if (!H.table[idx].occupied || H.table[idx].deleted) {
            H.table[idx] = {key, val, true, false};
            cout << "Размещено в ячейке " << idx << endl;
            return;
        }
        if (H.table[idx].key == key) {
            H.table[idx].value = val;
            cout << "Обновлено" << endl;
            return;
        }
        idx = (idx + step) % H.size;
    } while (idx != start);

    cout << "Таблица переполнена!" << endl;
}

bool dh_remove(DoubleHashTable& H, const string& key) {
    int idx = dh_hash1(key, H.size);
    int step = dh_hash2(key, H.size);
    int start = idx;

    do {
        if (H.table[idx].occupied && !H.table[idx].deleted && H.table[idx].key == key) {
            H.table[idx].occupied = false;
            H.table[idx].deleted = true;
            cout << "Удалено" << endl;
            return true;
        }
        if (!H.table[idx].occupied && !H.table[idx].deleted) break;

        idx = (idx + step) % H.size;
    } while (idx != start);

    cout << "Не найден" << endl;
    return false;
}

bool dh_search(DoubleHashTable& H, const string& key) {
    int idx = dh_hash1(key, H.size);
    int step = dh_hash2(key, H.size);
    int start = idx;

    do {
        if (H.table[idx].occupied && !H.table[idx].deleted && H.table[idx].key == key) {
            cout << "Найден: " << H.table[idx].value << endl;
            return true;
        }
        if (!H.table[idx].occupied && !H.table[idx].deleted) break;

        idx = (idx + step) % H.size;
    } while (idx != start);

    cout << "Не найден" << endl;
    return false;
}

void dh_display(DoubleHashTable& H) {
    cout << "ДВОЙНОЕ ХЕШ: ";
    bool empty = true;

    for (int i = 0; i < H.size; i++) {
        if (H.table[i].occupied) {
            cout << "[" << i << "]" << H.table[i].key << "->" << H.table[i].value << " ";
            empty = false;
        }
    }
    if (empty) cout << "пусто";
    cout << endl;
}
struct CEntry {
    string key;
    int value;
    bool occupied;
};

struct CuckooTable {
    vector<CEntry> t1;
    vector<CEntry> t2;
    int size;
};

int c_hash1(const string& key, int size) {
    int h = 0;
    for (char c : key) h = (h * 31 + c) % size;
    return h;
}

int c_hash2(const string& key, int size) {
    int h = 0;
    for (char c : key) h = (h * 37 + c) % size;
    return h;
}

void c_init(CuckooTable& T, int size) {
    T.size = size;
    T.t1.resize(size);
    T.t2.resize(size);
    for (int i = 0; i < size; i++) {
        T.t1[i].occupied = false;
        T.t2[i].occupied = false;
    }
}

void c_insert(CuckooTable& T, const string& key, int val) {
    cout << "КУКУШКА ВСТАВКА: " << key << "->" << val << endl;

    int pos1 = c_hash1(key, T.size);
    if (!T.t1[pos1].occupied) {
        T.t1[pos1] = {key, val, true};
        cout << "Размещено в t1[" << pos1 << "]" << endl;
        return;
    }

    CEntry temp = T.t1[pos1];
    T.t1[pos1] = {key, val, true};

    for (int i = 0; i < T.size; i++) {
        int pos2 = c_hash2(temp.key, T.size);
        if (!T.t2[pos2].occupied) {
            T.t2[pos2] = temp;
            cout << "Вытеснение -> t2[" << pos2 << "]" << endl;
            return;
        }

        swap(temp, T.t2[pos2]);

        pos1 = c_hash1(temp.key, T.size);
        if (!T.t1[pos1].occupied) {
            T.t1[pos1] = temp;
            return;
        }
        swap(temp, T.t1[pos1]);
    }

    cout << "Таблица переполнена!" << endl;
}

bool c_search(CuckooTable& T, const string& key) {
    int p1 = c_hash1(key, T.size);
    if (T.t1[p1].occupied && T.t1[p1].key == key) {
        cout << "Найден в t1: " << T.t1[p1].value << endl;
        return true;
    }

    int p2 = c_hash2(key, T.size);
    if (T.t2[p2].occupied && T.t2[p2].key == key) {
        cout << "Найден в t2: " << T.t2[p2].value << endl;
        return true;
    }

    cout << "Не найден" << endl;
    return false;
}

bool c_remove(CuckooTable& T, const string& key) {
    int p1 = c_hash1(key, T.size);
    if (T.t1[p1].occupied && T.t1[p1].key == key) {
        T.t1[p1].occupied = false;
        cout << "Удалено" << endl;
        return true;
    }

    int p2 = c_hash2(key, T.size);
    if (T.t2[p2].occupied && T.t2[p2].key == key) {
        T.t2[p2].occupied = false;
        cout << "Удалено" << endl;
        return true;
    }

    cout << "Не найден" << endl;
    return false;
}

void c_display(CuckooTable& T) {
    cout << "КУКУШКА: ";
    bool empty = true;

    for (int i = 0; i < T.size; i++) {
        if (T.t1[i].occupied) {
            cout << "[1:" << i << "]" << T.t1[i].key << "->" << T.t1[i].value << " ";
            empty = false;
        }
        if (T.t2[i].occupied) {
            cout << "[2:" << i << "]" << T.t2[i].key << "->" << T.t2[i].value << " ";
            empty = false;
        }
    }
    if (empty) cout << "пусто";
    cout << endl;
}

int main() {
    DoubleHashTable DH;
    CuckooTable CK;

    dh_init(DH, 10);
    c_init(CK, 10);

    while (true) {
        cout << "\nКоманды:\nINSERT key val\nDELETE key\nSEARCH key\nSHOW\nEXIT\n>>> ";

        string cmd;
        cin >> cmd;

        if (cmd == "INSERT") {
            string k; int v;
            cin >> k >> v;

            cout << "\n--- КУКУШКА ---\n";
            c_insert(CK, k, v);
            c_display(CK);

            cout << "\n--- ДВОЙНОЙ ХЕШ ---\n";
            dh_insert(DH, k, v);
            dh_display(DH);
        }
        else if (cmd == "DELETE") {
            string k;
            cin >> k;

            cout << "\n--- КУКУШКА ---\n";
            c_remove(CK, k);
            c_display(CK);

            cout << "\n--- ДВОЙНОЙ ХЕШ ---\n";
            dh_remove(DH, k);
            dh_display(DH);
        }
        else if (cmd == "SEARCH") {
            string k;
            cin >> k;

            cout << "\n--- КУКУШКА ---\n";
            c_search(CK, k);

            cout << "\n--- ДВОЙНОЙ ХЕШ ---\n";
            dh_search(DH, k);
        }
        else if (cmd == "SHOW") {
            cout << "\n--- КУКУШКА ---\n";
            c_display(CK);

            cout << "\n--- ДВОЙНОЙ ХЕШ ---\n";
            dh_display(DH);
        }
        else if (cmd == "EXIT") break;
        else cout << "Неизвестная команда\n";
    }

    return 0;
}
