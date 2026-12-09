#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

template <typename T>
struct DynArray {
    T* data = nullptr;
    int size = 0;
    size_t capacity = 0;

    void MPUSH(T value) {
        if (size == capacity) {
            int new_cap = capacity == 0 ? 1 : 2 * capacity;
            T* bigger = new T[new_cap];
            for (int i = 0; i < size; ++i) {
                bigger[i] = data[i];
            }
            delete[] data;
            data = bigger;
            capacity = new_cap;
        }
        data[size++] = value;
    }

    T MGET(int index) {
        if (index < 0 || index >= size) {
            return T();
        }
        return data[index];
    }

    void MDEL(int index) {
        if (index < 0 || index >= size) {
            return;
        }
        for (int i = index; i < size - 1; ++i) {
            data[i] = data[i + 1];
        }
        --size;
    }

    void MINSERT(int index, T value) {
        if (index < 0 || index > size) {
            return;
        }
        if (size == capacity) {
            int new_cap = capacity == 0 ? 1 : 2 * capacity;
            T* bigger = new T[new_cap];
            for (int i = 0; i < size; ++i) {
                bigger[i] = data[i];
            }
            delete[] data;
            data = bigger;
            capacity = new_cap;
        }
        for (int i = size; i > index; --i) {
            data[i] = data[i - 1];
        }
        data[index] = value;
        ++size;
    }

    void MREPLACE(int index, T value) {
        if (index < 0 || index >= size) {
            return;
        }
        data[index] = value;
    }

    int MLENGTH() {
        return size;
    }

    void MPRINT() {
        for (int i = 0; i < size; ++i) {
            cout << data[i] << " ";
        }
        cout << endl;
    }

    string MSERIALIZE() {
        string res;
        for (int i = 0; i < size; ++i) {
            if (i > 0) {
                res += " ";
            }
            res += to_string(data[i]);
        }
        return res;
    }
};

struct Node {
    int value;
    Node* next = nullptr;
    Node(int v) : value(v) {}
};

struct FList {
    Node* head = nullptr;

    void FPUSH_FRONT(int v) {
        Node* n = new Node(v);
        n->next = head;
        head = n;
    }

    void FPUSH_BACK(int v) {
        Node* n = new Node(v);
        if (!head) {
            head = n;
            return;
        }
        Node* cur = head;
        while (cur->next) {
            cur = cur->next;
        }
        cur->next = n;
    }

    void FINSERT_AFTER(int target, int v) {
        Node* cur = head;
        while (cur && cur->value != target) {
            cur = cur->next;
        }
        if (!cur) {
            return;
        }
        Node* n = new Node(v);
        n->next = cur->next;
        cur->next = n;
    }

    void FINSERT_BEFORE(int target, int v) {
        if (!head) {
            return;
        }
        if (head->value == target) {
            FPUSH_FRONT(v);
            return;
        }
        Node* cur = head;
        while (cur->next && cur->next->value != target) {
            cur = cur->next;
        }
        if (!cur->next) {
            return;
        }
        Node* n = new Node(v);
        n->next = cur->next;
        cur->next = n;
    }

    void FPOP_FRONT() {
        if (!head) {
            return;
        }
        Node* t = head;
        head = head->next;
        delete t;
    }

    void FPOP_BACK() {
        if (!head) {
            return;
        }
        if (!head->next) {
            delete head;
            head = nullptr;
            return;
        }
        Node* cur = head;
        while (cur->next->next) {
            cur = cur->next;
        }
        delete cur->next;
        cur->next = nullptr;
    }

    void FDEL_AFTER(int target) {
        Node* cur = head;
        while (cur && cur->value != target) {
            cur = cur->next;
        }
        if (!cur || !cur->next) {
            return;
        }
        Node* t = cur->next;
        cur->next = t->next;
        delete t;
    }

    void FDEL_BEFORE(int target) {
        if (!head || head->value == target) {
            return;
        }
        if (head->next && head->next->value == target) {
            FPOP_FRONT();
            return;
        }
        Node* cur = head;
        while (cur->next && cur->next->next && cur->next->next->value != target) {
            cur = cur->next;
        }
        if (!cur->next || !cur->next->next) {
            return;
        }
        Node* t = cur->next;
        cur->next = t->next;
        delete t;
    }

    void FDEL_BY_VALUE(int v) {
        if (!head) {
            return;
        }
        if (head->value == v) {
            FPOP_FRONT();
            return;
        }
        Node* cur = head;
        while (cur->next && cur->next->value != v) {
            cur = cur->next;
        }
        if (!cur->next) {
            return;
        }
        Node* t = cur->next;
        cur->next = t->next;
        delete t;
    }

    bool FFIND(int v) {
        Node* cur = head;
        while (cur) {
            if (cur->value == v) {
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    void FPRINT() {
        Node* cur = head;
        while (cur) {
            cout << cur->value << " ";
            cur = cur->next;
        }
        cout << endl;
    }

    void FPRINT_REC(Node* cur) {
        if (!cur) {
            return;
        }
        cout << cur->value << " ";
        FPRINT_REC(cur->next);
    }

    void FPRINT_REC() {
        FPRINT_REC(head);
        cout << endl;
    }

    void FPRINT_REVERSE(Node* cur) {
        if (!cur) {
            return;
        }
        FPRINT_REVERSE(cur->next);
        cout << cur->value << " ";
    }

    void FPRINT_REVERSE() {
        FPRINT_REVERSE(head);
        cout << endl;
    }

    string MSERIALIZE() {
        string s;
        Node* cur = head;
        while (cur) {
            if (cur != head) {
                s += " ";
            }
            s += to_string(cur->value);
            cur = cur->next;
        }
        return s;
    }
};

struct DNode {
    int value;
    DNode* prev = nullptr;
    DNode* next = nullptr;
    DNode(int v) : value(v) {}
};

struct DList {
    DNode* head = nullptr;
    DNode* tail = nullptr;

    void LPUSH_FRONT(int v) {
        DNode* n = new DNode(v);
        n->next = head;
        if (head) {
            head->prev = n;
        } else {
            tail = n;
        }
        head = n;
    }

    void LPUSH_BACK(int v) {
        DNode* n = new DNode(v);
        n->prev = tail;
        if (tail) {
            tail->next = n;
        } else {
            head = n;
        }
        tail = n;
    }

    void LINSERT_AFTER(int target, int v) {
        DNode* cur = head;
        while (cur && cur->value != target) {
            cur = cur->next;
        }
        if (!cur) {
            return;
        }
        DNode* n = new DNode(v);
        n->prev = cur;
        n->next = cur->next;
        if (cur->next) {
            cur->next->prev = n;
        } else {
            tail = n;
        }
        cur->next = n;
    }

    void LINSERT_BEFORE(int target, int v) {
        DNode* cur = head;
        while (cur && cur->value != target) {
            cur = cur->next;
        }
        if (!cur) {
            return;
        }
        DNode* n = new DNode(v);
        n->prev = cur->prev;
        n->next = cur;
        if (cur->prev) {
            cur->prev->next = n;
        } else {
            head = n;
        }
        cur->prev = n;
    }

    void LPOP_FRONT() {
        if (!head) {
            return;
        }
        DNode* t = head;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete t;
    }

    void LPOP_BACK() {
        if (!tail) {
            return;
        }
        DNode* t = tail;
        tail = tail->prev;
        if (tail) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete t;
    }

    void LDEL_AFTER(int target) {
        DNode* cur = head;
        while (cur && cur->value != target) {
            cur = cur->next;
        }
        if (!cur || !cur->next) {
            return;
        }
        DNode* t = cur->next;
        cur->next = t->next;
        if (t->next) {
            t->next->prev = cur;
        } else {
            tail = cur;
        }
        delete t;
    }

    void LDEL_BEFORE(int target) {
        DNode* cur = head;
        while (cur && cur->value != target) {
            cur = cur->next;
        }
        if (!cur || !cur->prev) {
            return;
        }
        DNode* t = cur->prev;
        cur->prev = t->prev;
        if (t->prev) {
            t->prev->next = cur;
        } else {
            head = cur;
        }
        delete t;
    }

    void LDEL_BY_VALUE(int v) {
        DNode* cur = head;
        while (cur && cur->value != v) {
            cur = cur->next;
        }
        if (!cur) {
            return;
        }
        if (cur->prev) {
            cur->prev->next = cur->next;
        } else {
            head = cur->next;
        }
        if (cur->next) {
            cur->next->prev = cur->prev;
        } else {
            tail = cur->prev;
        }
        delete cur;
    }

    bool LFIND(int v) {
        DNode* cur = head;
        while (cur) {
            if (cur->value == v) {
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    void LPRINT() {
        DNode* cur = head;
        while (cur) {
            cout << cur->value << " ";
            cur = cur->next;
        }
        cout << endl;
    }

    void LPRINT_REVERSE() {
        DNode* cur = tail;
        while (cur) {
            cout << cur->value << " ";
            cur = cur->prev;
        }
        cout << endl;
    }

    string MSERIALIZE() {
        string s;
        DNode* cur = head;
        while (cur) {
            if (cur != head) {
                s += " ";
            }
            s += to_string(cur->value);
            cur = cur->next;
        }
        return s;
    }
};

struct Stack {
    DynArray<int> data;

    void SPUSH(int v) {
        data.MPUSH(v);
    }

    int SPOP() {
        if (data.MLENGTH() == 0) {
            return 0;
        }
        int v = data.MGET(data.MLENGTH() - 1);
        data.MDEL(data.MLENGTH() - 1);
        return v;
    }

    void SPRINT() {
        for (int i = data.MLENGTH() - 1; i >= 0; --i) {
            cout << data.MGET(i) << " ";
        }
        cout << endl;
    }

    string MSERIALIZE() {
        return data.MSERIALIZE();
    }
};

struct Queue {
    DynArray<int> data;

    void QPUSH(int v) {
        data.MPUSH(v);
    }

    int QPOP() {
        if (data.MLENGTH() == 0) {
            return 0;
        }
        int v = data.MGET(0);
        data.MDEL(0);
        return v;
    }

    void QPRINT() {
        for (int i = 0; i < data.MLENGTH(); ++i) {
            cout << data.MGET(i) << " ";
        }
        cout << endl;
    }

    string MSERIALIZE() {
        return data.MSERIALIZE();
    }
};

struct TreeNode {
    int value;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    TreeNode(int v) : value(v) {}
};

struct BST {
    TreeNode* root = nullptr;

    TreeNode* insertRec(TreeNode* node, int v) {
        if (!node) {
            return new TreeNode(v);
        }
        if (v < node->value) {
            node->left = insertRec(node->left, v);
        } else if (v > node->value) {
            node->right = insertRec(node->right, v);
        }
        return node;
    }

    void TINSERT(int v) {
        root = insertRec(root, v);
    }

    bool TGET(int v) {
        TreeNode* cur = root;
        while (cur) {
            if (v == cur->value) {
                return true;
            }
            if (v < cur->value) {
                cur = cur->left;
            } else {
                cur = cur->right;
            }
        }
        return false;
    }

    int countNodes(TreeNode* node) {
        if (!node) {
            return 0;
        }
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    bool isCompleteRec(TreeNode* node, int index, int n) {
        if (!node) {
            return true;
        }
        if (index >= n) {
            return false;
        }
        return isCompleteRec(node->left, 2 * index + 1, n) &&
               isCompleteRec(node->right, 2 * index + 2, n);
    }

    bool TISCOMPLETE() {
        int n = countNodes(root);
        return isCompleteRec(root, 0, n);
    }

    void printRec(TreeNode* node) {
        if (!node) {
            return;
        }
        printRec(node->left);
        cout << node->value << " ";
        printRec(node->right);
    }

    void TPRINT() {
        printRec(root);
        cout << endl;
    }

    void serializeRec(TreeNode* node, string& out) {
        if (!node) {
            return;
        }
        serializeRec(node->left, out);
        if (!out.empty()) {
            out += " ";
        }
        out += to_string(node->value);
        serializeRec(node->right, out);
    }

    string MSERIALIZE() {
        string out;
        serializeRec(root, out);
        return out;
    }
};

string findInFile(string path, string structKey) {
    ifstream in(path);
    string line;
    char c;
    while (in.get(c)) {
        if (c == ';') {
            if (line.substr(0, structKey.size()) == structKey) {
                return line;
            }
            line = "";
        } else {
            line += c;
        }
    }
    return "nothing";
}

string firstTwo(string stroke, string structName) {
    istringstream iss(stroke);
    string first, second;
    iss >> first >> second;
    return structName + " " + second;
}

struct storage {
    void saveLine(string path, string prefix, string name, string serialized) {
        ifstream in(path);
        string all;
        char c;
        while (in.get(c)) {
            all += c;
        }
        in.close();

        string key = prefix + " " + name;
        string newLine = key + " " + serialized + ";";

        size_t pos = all.find(key);
        if (pos == string::npos) {
            all += newLine;
        } else {
            size_t end = all.find(';', pos);
            all = all.substr(0, pos) + newLine + all.substr(end + 1);
        }

        ofstream out(path);
        out << all;
    }

    DynArray<int> parseArray(string line) {
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        DynArray<int> arr;
        string val;
        while (iss >> val) {
            arr.MPUSH(stoi(val));
        }
        return arr;
    }

    void handleArray(string path, string query, string line) {
        DynArray<int> arr = parseArray(line);
        istringstream q(query);
        string cmd, name, val;
        q >> cmd >> name;

        if (cmd == "MPUSH") {
            q >> val;
            arr.MPUSH(stoi(val));
            saveLine(path, "MARRAY", name, arr.MSERIALIZE());
        }
        if (cmd == "MGET") {
            q >> val;
            int idx = stoi(val);
            if (idx < 0 || idx >= arr.MLENGTH()) {
                cout << "размер указан некорректно" << endl;
            } else {
                cout << arr.MGET(idx) << endl;
            }
        }
        if (cmd == "MDEL") {
            q >> val;
            int idx = stoi(val);
            if (idx < 0 || idx >= arr.MLENGTH()) {
                cout << "размер указан некорректно" << endl;
            } else {
                arr.MDEL(idx);
                saveLine(path, "MARRAY", name, arr.MSERIALIZE());
            }
        }
        if (cmd == "MINSERT") {
            string idx, v;
            q >> idx >> v;
            arr.MINSERT(stoi(idx), stoi(v));
            saveLine(path, "MARRAY", name, arr.MSERIALIZE());
        }
        if (cmd == "MREPLACE") {
            string idx, v;
            q >> idx >> v;
            arr.MREPLACE(stoi(idx), stoi(v));
            saveLine(path, "MARRAY", name, arr.MSERIALIZE());
        }
        if (cmd == "MLEN") {
            cout << arr.MLENGTH() << endl;
        }
        if (cmd == "MPRINT") {
            arr.MPRINT();
        }

        arr.MPRINT();
    }

    FList parseList(string line) {
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        FList lst;
        string val;
        while (iss >> val) {
            lst.FPUSH_BACK(stoi(val));
        }
        return lst;
    }

    void handleList(string path, string query, string line) {
        FList lst = parseList(line);
        istringstream q(query);
        string cmd, name, val;
        q >> cmd >> name;

        if (cmd == "FPUSH_FRONT") {
            q >> val;
            lst.FPUSH_FRONT(stoi(val));
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FPUSH_BACK") {
            q >> val;
            lst.FPUSH_BACK(stoi(val));
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FINSERT_BEFORE") {
            string target, v;
            q >> target >> v;
            lst.FINSERT_BEFORE(stoi(target), stoi(v));
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FINSERT_AFTER") {
            string target, v;
            q >> target >> v;
            lst.FINSERT_AFTER(stoi(target), stoi(v));
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FPOP_FRONT") {
            lst.FPOP_FRONT();
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FPOP_BACK") {
            lst.FPOP_BACK();
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FDEL_BEFORE") {
            q >> val;
            lst.FDEL_BEFORE(stoi(val));
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FDEL_AFTER") {
            q >> val;
            lst.FDEL_AFTER(stoi(val));
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FDEL_BY_VALUE") {
            q >> val;
            lst.FDEL_BY_VALUE(stoi(val));
            saveLine(path, "FLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "FFIND") {
            q >> val;
            if (lst.FFIND(stoi(val))) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }
        if (cmd == "FPRINT") {
            lst.FPRINT();
        }
        if (cmd == "FPRINT_REC") {
            lst.FPRINT_REC();
        }
        if (cmd == "FPRINT_REVERSE") {
            lst.FPRINT_REVERSE();
        }

        lst.FPRINT();
    }

    DList parseDList(string line) {
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        DList lst;
        string val;
        while (iss >> val) {
            lst.LPUSH_BACK(stoi(val));
        }
        return lst;
    }

    void handleDList(string path, string query, string line) {
        DList lst = parseDList(line);
        istringstream q(query);
        string cmd, name, val;
        q >> cmd >> name;

        if (cmd == "LPUSH_FRONT") {
            q >> val;
            lst.LPUSH_FRONT(stoi(val));
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LPUSH_BACK") {
            q >> val;
            lst.LPUSH_BACK(stoi(val));
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LINSERT_BEFORE") {
            string target, v;
            q >> target >> v;
            lst.LINSERT_BEFORE(stoi(target), stoi(v));
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LINSERT_AFTER") {
            string target, v;
            q >> target >> v;
            lst.LINSERT_AFTER(stoi(target), stoi(v));
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LPOP_FRONT") {
            lst.LPOP_FRONT();
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LPOP_BACK") {
            lst.LPOP_BACK();
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LDEL_BEFORE") {
            q >> val;
            lst.LDEL_BEFORE(stoi(val));
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LDEL_AFTER") {
            q >> val;
            lst.LDEL_AFTER(stoi(val));
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LDEL_BY_VALUE") {
            q >> val;
            lst.LDEL_BY_VALUE(stoi(val));
            saveLine(path, "DLIST", name, lst.MSERIALIZE());
        }
        if (cmd == "LFIND") {
            q >> val;
            if (lst.LFIND(stoi(val))) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }
        if (cmd == "LPRINT") {
            lst.LPRINT();
        }
        if (cmd == "LPRINT_REVERSE") {
            lst.LPRINT_REVERSE();
        }

        lst.LPRINT();
    }

    Stack parseStack(string line) {
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        Stack s;
        string val;
        while (iss >> val) {
            s.SPUSH(stoi(val));
        }
        return s;
    }

    void handleStack(string path, string query, string line) {
        Stack s = parseStack(line);
        istringstream q(query);
        string cmd, name, val;
        q >> cmd >> name;

        if (cmd == "SPUSH") {
            q >> val;
            s.SPUSH(stoi(val));
            saveLine(path, "STACK", name, s.MSERIALIZE());
        }
        if (cmd == "SPOP") {
            cout << s.SPOP() << endl;
            saveLine(path, "STACK", name, s.MSERIALIZE());
        }
        if (cmd == "SPRINT") {
            s.SPRINT();
        }

        s.SPRINT();
    }

    Queue parseQueue(string line) {
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        Queue q1;
        string val;
        while (iss >> val) {
            q1.QPUSH(stoi(val));
        }
        return q1;
    }

    void handleQueue(string path, string query, string line) {
        Queue q1 = parseQueue(line);
        istringstream q(query);
        string cmd, name, val;
        q >> cmd >> name;

        if (cmd == "QPUSH") {
            q >> val;
            q1.QPUSH(stoi(val));
            saveLine(path, "QUEUE", name, q1.MSERIALIZE());
        }
        if (cmd == "QPOP") {
            cout << q1.QPOP() << endl;
            saveLine(path, "QUEUE", name, q1.MSERIALIZE());
        }
        if (cmd == "QPRINT") {
            q1.QPRINT();
        }

        q1.QPRINT();
    }

    BST parseTree(string line) {
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        BST tree;
        string val;
        while (iss >> val) {
            tree.TINSERT(stoi(val));
        }
        return tree;
    }

    void handleTree(string path, string query, string line) {
        BST tree = parseTree(line);
        istringstream q(query);
        string cmd, name, val;
        q >> cmd >> name;

        if (cmd == "TINSERT") {
            q >> val;
            tree.TINSERT(stoi(val));
            saveLine(path, "TREE", name, tree.MSERIALIZE());
        }
        if (cmd == "TGET") {
            q >> val;
            if (tree.TGET(stoi(val))) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }
        if (cmd == "TISCOMPLETE") {
            if (tree.TISCOMPLETE()) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }
        if (cmd == "TPRINT") {
            tree.TPRINT();
        }

        tree.TPRINT();
    }
};

int main(int argc, char *argv[]) {
    string file, query;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            file = argv[++i];
        }
        if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
        }
    }

    if (file.empty() || query.empty()) {
        return 1;
    }

    storage DB;
    switch (query[0]) {
        case 'M': {
            string key = firstTwo(query, "MARRAY");
            string line = findInFile(file, key);
            DB.handleArray(file, query, line);
            break;
        }
        case 'F': {
            string key = firstTwo(query, "FLIST");
            string line = findInFile(file, key);
            DB.handleList(file, query, line);
            break;
        }
        case 'L': {
            string key = firstTwo(query, "DLIST");
            string line = findInFile(file, key);
            DB.handleDList(file, query, line);
            break;
        }
        case 'S': {
            string key = firstTwo(query, "STACK");
            string line = findInFile(file, key);
            DB.handleStack(file, query, line);
            break;
        }
        case 'Q': {
            string key = firstTwo(query, "QUEUE");
            string line = findInFile(file, key);
            DB.handleQueue(file, query, line);
            break;
        }
        case 'T': {
            string key = firstTwo(query, "TREE");
            string line = findInFile(file, key);
            DB.handleTree(file, query, line);
            break;
        }
    }
    return 0;
}