#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Node {
    string val;
    Node* next;
};

struct CustomHash {
    int tableSize;
    Node** buckets;
};

int getHash(const string& s, int mod)
{
    unsigned long long h = 5381;
    for (unsigned char c : s)   
        h = ((h << 5) + h) + c; //h * 33 + c

    return h % mod;
}


void initSet(CustomHash& s, int size = 1009) {
    s.tableSize = size;
    s.buckets = new Node*[size];
    for (int i = 0; i < size; i++)
        s.buckets[i] = nullptr;
}

bool checkElem(const CustomHash& s, const string& val) {
    int h = getHash(val, s.tableSize);
    Node* cur = s.buckets[h];
    while (cur) {
        if (cur->val == val) return true;
        cur = cur->next;
    }
    return false;
}

void addElem(CustomHash& s, const string& val) {
    if (checkElem(s, val)) return;

    int h = getHash(val, s.tableSize);
    Node* n = new Node{val, s.buckets[h]};
    s.buckets[h] = n;
}

void removeElem(CustomHash& s, const string& val) {
    int h = getHash(val, s.tableSize);

    Node* cur = s.buckets[h];
    Node* prev = nullptr;

    while (cur) {
        if (cur->val == val) {
            if (prev == nullptr)
                s.buckets[h] = cur->next;
            else
                prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

bool loadFromFile(CustomHash& s, const string& path) {
    ifstream in(path);
    if (!in.is_open()) {
        cout << "Ошибка: файл не найден\n";
        return false;
    }

    string line;
    while (getline(in, line)) {
        if (!line.empty())
            addElem(s, line);
    }

    return true;
}

void saveToFile(const CustomHash& s, const string& path) {
    ofstream out(path, ios::trunc);
    for (int i = 0; i < s.tableSize; i++) {
        Node* cur = s.buckets[i];
        while (cur) {
            out << cur->val << "\n";
            cur = cur->next;
        }
    }
}

void freeSet(CustomHash& s) {
    for (int i = 0; i < s.tableSize; i++) {
        Node* cur = s.buckets[i];
        while (cur) {
            Node* t = cur;
            cur = cur->next;
            delete t;
        }
    }
    delete[] s.buckets;
}

void processCommand(CustomHash& set, const string& cmd, const string& arg, const string& file) {
    if (cmd == "SETADD") {
        addElem(set, arg);
        saveToFile(set, file);
        cout << "SETADD выполнено\n";
    }
    else if (cmd == "SETDEL") {
        removeElem(set, arg);
        saveToFile(set, file);
        cout << "SETDEL выполнено\n";
    }
    else if (cmd == "SET_AT") {
        cout << (checkElem(set, arg) ? "YES" : "NO") << endl;
    }
    else {
        cout << "Ошибка: неизвестная команда\n";
    }
}

bool parseArgs(int argc, char* argv[], string& file, string& query) {
    if (argc != 5) {
        return false;
    }

    for (int i = 1; i < 5; i++) {
        string key = argv[i];
        if (key == "--file") {
            file = argv[++i];
        } else if (key == "--query") {
            query = argv[++i];
        }
    }

    return !(file.empty() || query.empty());
}

void runQuery(const string& file, const string& query) {
    CustomHash set;
    initSet(set);

    if (!loadFromFile(set, file)) {
        freeSet(set);
        return;
    }

    string cmd, arg;
    size_t p = query.find(' ');
    if (p == string::npos)
        cmd = query;
    else {
        cmd = query.substr(0, p);
        arg = query.substr(p + 1);
    }

    processCommand(set, cmd, arg, file);

    freeSet(set);
}

int main(int argc, char* argv[]) {
    string file, query;

    if (!parseArgs(argc, argv, file, query))
        return 1;

    runQuery(file, query);
    return 0;
}
