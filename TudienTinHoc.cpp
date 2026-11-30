#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

const int TABLE_SIZE = 26;
const string DATA_FILE = "dictionary.txt";

struct Word {
    string term;
    string pos;
    string meaning;
    string example;

};

struct Node {
    Word data;
    Node* next;
};

struct HashTable {
    Node* buckets[TABLE_SIZE];
};

string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) {
        start++;
    }
    size_t end = s.size();
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) {
        end--;
    }
    return s.substr(start, end - start);
}

string toLowerStr(const string& s) {
    string res = s;
    for (size_t i = 0; i < res.size(); i++) {
        res[i] = static_cast<char>(tolower(static_cast<unsigned char>(res[i])));
    }
    return res;
}

bool isValidTerm(const string& term) {
    if (term.empty()) return false;
    unsigned char first = static_cast<unsigned char>(term[0]);
    if (!isalpha(first)) return false;
    for (size_t i = 0; i < term.size(); i++) {
        unsigned char c = static_cast<unsigned char>(term[i]);
        if (!isalnum(c) && c != ' ' && c != '-' && c != '_' && c != '+' && c != '#') {
            return false;
        }
    }
    return true;
}

bool hasPipeChar(const string& s) {
    return s.find('|') != string::npos;
}

int getBucketIndex(const string& term) {
    if (term.empty()) return -1;
    unsigned char first = static_cast<unsigned char>(tolower(static_cast<unsigned char>(term[0])));
    if (first >= 'a' && first <= 'z') {
        return static_cast<int>(first - 'a');
    }
    return -1;
}

void initTable(HashTable& ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        ht.buckets[i] = NULL;
    }
}

void clearTable(HashTable& ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* curr = ht.buckets[i];
        while (curr != NULL) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
        ht.buckets[i] = NULL;
    }
}

Node* findNode(const HashTable& ht, const string& rawTerm, int& outIndex) {
    string key = toLowerStr(trim(rawTerm));
    outIndex = getBucketIndex(key);
    if (outIndex < 0 || outIndex >= TABLE_SIZE) return NULL;

    Node* curr = ht.buckets[outIndex];
    while (curr != NULL) {
        if (curr->data.term == key) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

bool insertWord(HashTable& ht, const Word& w, bool silent = false) {
    Word item;
    item.term = toLowerStr(trim(w.term));
    item.pos = trim(w.pos);
    item.meaning = trim(w.meaning);
    item.example = trim(w.example);

    if (!isValidTerm(item.term)) {
        if (!silent) {
            cout << "[Loi] Tu khong hop le! Phai bat dau bang chu cai a-z va khong chua ky tu dac biet la.\n";
        }
        return false;
    }
    if (item.meaning.empty()) {
        if (!silent) {
            cout << "[Loi] Nghia tieng Viet khong duoc de trong.\n";
        }
        return false;
    }
    if (hasPipeChar(item.term) || hasPipeChar(item.pos) || hasPipeChar(item.meaning) || hasPipeChar(item.example)) {
        if (!silent) {
            cout << "[Loi] Khong duoc nhap ky tu '|'.\n";
        }
        return false;
    }

    int idx = getBucketIndex(item.term);
    if (idx < 0 || idx >= TABLE_SIZE) {
        if (!silent) {
            cout << "[Loi] Khong xac dinh duoc nhom chu cai.\n";
        }
        return false;
    }

    int dummyIdx = -1;
    if (findNode(ht, item.term, dummyIdx) != NULL) {
        if (!silent) {
            cout << "[Loi] Tu '" << item.term << "' da ton tai trong tu dien. Hay dung chuc nang Sua de cap nhat.\n";
        }
        return false;
    }

    Node* newNode = new Node;
    newNode->data = item;
    newNode->next = NULL;

    if (ht.buckets[idx] == NULL || item.term < ht.buckets[idx]->data.term) {
        newNode->next = ht.buckets[idx];
        ht.buckets[idx] = newNode;
    } else {
        Node* curr = ht.buckets[idx];
        while (curr->next != NULL && curr->next->data.term < item.term) {
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }
    return true;
}

void printWordDetail(const Word& w) {
    cout << "----------------------------------------\n";
    cout << "Tu vung : " << w.term;
    if (!w.pos.empty()) cout << " (" << w.pos << ")";
    cout << "\n";
    cout << "Nghia   : " << w.meaning << "\n";
    if (!w.example.empty()) {
        cout << "Vi du   : " << w.example << "\n";
    }
    cout << "----------------------------------------\n";
}

void searchWordUI(const HashTable& ht) {
    string raw;
    cout << "Nhap tu can tra cuu: ";
    getline(cin, raw);

    int idx = -1;
    Node* found = findNode(ht, raw, idx);
    if (found == NULL) {
        cout << "[Thong bao] Khong tim thay tu '" << trim(raw) << "' trong tu dien.\n";
    } else {
        cout << "[Tim thay tai nhom chu cai '" << static_cast<char>('A' + idx) << "']\n";
        printWordDetail(found->data);
    }
}

void updateWordUI(HashTable& ht) {
    string raw;
    cout << "Nhap tu can sua thong tin: ";
    getline(cin, raw);

    int idx = -1;
    Node* target = findNode(ht, raw, idx);
    if (target == NULL) {
        cout << "[Loi] Khong tim thay tu '" << trim(raw) << "' de sua.\n";
        return;
    }

    cout << "Thong tin hien tai:\n";
    printWordDetail(target->data);

    string newPos, newMeaning, newExample;
    cout << "Nhap loai tu moi (de trong neu giu nguyen): ";
    getline(cin, newPos);
    newPos = trim(newPos);

    cout << "Nhap nghia moi (de trong neu giu nguyen): ";
    getline(cin, newMeaning);
    newMeaning = trim(newMeaning);

    cout << "Nhap vi du moi (de trong neu giu nguyen): ";
    getline(cin, newExample);
    newExample = trim(newExample);

    if (hasPipeChar(newPos) || hasPipeChar(newMeaning) || hasPipeChar(newExample)) {
        cout << "[Loi] Khong duoc nhap ky tu '|'. Cap nhat that bai.\n";
        return;
    }

    if (!newPos.empty()) target->data.pos = newPos;
    if (!newMeaning.empty()) target->data.meaning = newMeaning;
    if (!newExample.empty()) target->data.example = newExample;

    cout << "[Thanh cong] Da cap nhat thong tin tu '" << target->data.term << "'.\n";
}

void deleteWordUI(HashTable& ht) {
    string raw;
    cout << "Nhap tu can xoa: ";
    getline(cin, raw);

    string key = toLowerStr(trim(raw));
    int idx = getBucketIndex(key);
    if (idx < 0 || idx >= TABLE_SIZE || ht.buckets[idx] == NULL) {
        cout << "[Loi] Khong tim thay tu '" << trim(raw) << "' de xoa.\n";
        return;
    }

    Node* curr = ht.buckets[idx];
    Node* prev = NULL;
    while (curr != NULL && curr->data.term != key) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        cout << "[Loi] Khong tim thay tu '" << trim(raw) << "' de xoa.\n";
        return;
    }

    if (prev == NULL) {
        ht.buckets[idx] = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    cout << "[Thanh cong] Da xoa tu '" << key << "' khoi tu dien.\n";
}

void displayByLetter(const HashTable& ht) {
    string input;
    cout << "Nhap chu cai (A-Z): ";
    getline(cin, input);
    input = trim(input);

    if (input.size() != 1 || !isalpha(static_cast<unsigned char>(input[0]))) {
        cout << "[Loi] Vui long nhap dung mot chu cai tu A den Z.\n";
        return;
    }

    int idx = static_cast<int>(tolower(static_cast<unsigned char>(input[0])) - 'a');
    char letter = static_cast<char>('A' + idx);
    Node* curr = ht.buckets[idx];

    if (curr == NULL) {
        cout << "[Thong bao] Khong co tu nao bat dau bang chu cai '" << letter << "'.\n";
        return;
    }

    int count = 0;
    cout << "\n=== DANH SACH TU BAT DAU BANG CHU '" << letter << "' ===\n";
    while (curr != NULL) {
        count++;
        cout << count << ". " << curr->data.term;
        if (!curr->data.pos.empty()) cout << " [" << curr->data.pos << "]";
        cout << " : " << curr->data.meaning;
        if (!curr->data.example.empty()) cout << " | VD: " << curr->data.example;
        cout << "\n";
        curr = curr->next;
    }
    cout << "Tong cong: " << count << " tu.\n";
}

void displayAll(const HashTable& ht) {
    int totalWords = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* curr = ht.buckets[i];
        if (curr == NULL) continue;

        cout << "\n--- Nhom chu cai '" << static_cast<char>('A' + i) << "' ---\n";
        int idxInBucket = 0;
        while (curr != NULL) {
            idxInBucket++;
            totalWords++;
            cout << "  " << idxInBucket << ") " << curr->data.term;
            if (!curr->data.pos.empty()) cout << " (" << curr->data.pos << ")";
            cout << " - " << curr->data.meaning;
            if (!curr->data.example.empty()) cout << " [VD: " << curr->data.example << "]";
            cout << "\n";
            curr = curr->next;
        }
    }

    if (totalWords == 0) {
        cout << "\n[Thong bao] Tu dien hien dang rong.\n";
    } else {
        cout << "\nTong so tu trong tu dien: " << totalWords << " tu.\n";
    }
}

void saveToFile(const HashTable& ht, const string& filename = DATA_FILE) {
    ofstream fout(filename.c_str());
    if (!fout.is_open()) {
        cout << "[Loi] Khong the mo file '" << filename << "' de ghi du lieu.\n";
        return;
    }

    int savedCount = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* curr = ht.buckets[i];
        while (curr != NULL) {
            fout << curr->data.term << "|"
                 << curr->data.pos << "|"
                 << curr->data.meaning << "|"
                 << curr->data.example << "\n";
            savedCount++;
            curr = curr->next;
        }
    }

    fout.close();
    cout << "[Thanh cong] Da luu " << savedCount << " tu vao file '" << filename << "'.\n";
}

void loadFromFile(HashTable& ht, const string& filename = DATA_FILE) {
    ifstream fin(filename.c_str());
    if (!fin.is_open()) {
        cout << "[Thong bao] Chua co file '" << filename << "'. Se tao moi khi luu.\n";
        return;
    }

    clearTable(ht);
    string line;
    int loaded = 0;
    int skipped = 0;

    while (getline(fin, line)) {
        line = trim(line);
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        size_t p2 = (p1 == string::npos) ? string::npos : line.find('|', p1 + 1);
        size_t p3 = (p2 == string::npos) ? string::npos : line.find('|', p2 + 1);

        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) {
            skipped++;
            continue;
        }

        Word w;
        w.term = line.substr(0, p1);
        w.pos = line.substr(p1 + 1, p2 - p1 - 1);
        w.meaning = line.substr(p2 + 1, p3 - p2 - 1);
        w.example = line.substr(p3 + 1);

        if (insertWord(ht, w, true)) {
            loaded++;
        } else {
            skipped++;
        }
    }

    fin.close();
    cout << "[Thong bao] Da doc " << loaded << " tu tu '" << filename << "'";
    if (skipped > 0) cout << " (bo qua " << skipped << " dong loi)";
    cout << ".\n";
}

void seedSampleData(HashTable& ht) {
    Word samples[] = {
        {"algorithm", "n", "Thuat toan", "A sorting algorithm orders elements efficiently."},
        {"array", "n", "Mang", "An array stores elements in contiguous memory."},
        {"binary tree", "n", "Cay nhi phan", "Each node in a binary tree has at most two children."},
        {"cache", "n", "Bo nho dem", "CPU cache speeds up access to frequently used data."},
        {"compiler", "n", "Trinh bien dich", "A compiler translates source code into machine code."},
        {"deadlock", "n", "Khoa chet", "Deadlock occurs when processes wait indefinitely for resources."},
        {"encryption", "n", "Ma hoa", "Encryption protects data during transmission."},
        {"graph", "n", "Do thi", "A graph consists of vertices connected by edges."},
        {"hash table", "n", "Bang bam", "A hash table maps keys to indices using a hash function."},
        {"inheritance", "n", "Ke thua", "Inheritance lets a class derive properties from another class."},
        {"kernel", "n", "Nhan he dieu hanh", "The kernel manages system resources and hardware access."},
        {"linked list", "n", "Danh sach lien ket", "A linked list connects nodes using pointers."},
        {"mutex", "n", "Khoa loai tru lan nhau", "A mutex prevents race conditions in multithreading."},
        {"network", "n", "Mang may tinh", "Devices communicate over a computer network."},
        {"pointer", "n", "Con tro", "A pointer stores the memory address of a variable."},
        {"queue", "n", "Hang doi", "A queue follows the FIFO principle."},
        {"recursion", "n", "De quy", "Recursion occurs when a function calls itself."},
        {"stack", "n", "Ngan xep", "A stack follows the LIFO principle."},
        {"thread", "n", "Tieu trinh", "A thread is the smallest unit of CPU execution."},
        {"variable", "n", "Bien", "A variable holds a value that can change during execution."}
    };

    int n = sizeof(samples) / sizeof(samples[0]);
    int added = 0;
    for (int i = 0; i < n; i++) {
        if (insertWord(ht, samples[i], true)) {
            added++;
        }
    }
    cout << "[Thanh cong] Da nap them " << added << " thuat ngu tin hoc mau.\n";
}

int readMenuChoice() {
    string line;
    cout << "\nChon chuc nang: ";
    if (!getline(cin, line)) return -1;
    line = trim(line);
    if (line.empty()) return -1;

    for (size_t i = 0; i < line.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(line[i]))) {
            return -1;
        }
    }

    try {
        return stoi(line);
    } catch (...) {
        return -1;
    }
}

void addWordUI(HashTable& ht) {
    Word w;
    cout << "Nhap tu tieng Anh: ";
    getline(cin, w.term);
    cout << "Nhap loai tu (n, v, adj, phr...): ";
    getline(cin, w.pos);
    cout << "Nhap nghia tieng Viet: ";
    getline(cin, w.meaning);
    cout << "Nhap vi du minh hoa: ";
    getline(cin, w.example);

    if (insertWord(ht, w, false)) {
        cout << "[Thanh cong] Da them tu '" << toLowerStr(trim(w.term)) << "' vao tu dien.\n";
    }
}

void printMenu() {
    cout << "\n================ TU DIEN TIN HOC (HASH TABLE + LINKED LIST) ================\n";
    cout << "1. Them tu moi\n";
    cout << "2. Tra cuu tu\n";
    cout << "3. Sua thong tin tu\n";
    cout << "4. Xoa tu khoi tu dien\n";
    cout << "5. Hien thi danh sach tu theo chu cai (A-Z)\n";
    cout << "6. Hien thi toan bo tu dien\n";
    cout << "7. Luu tu dien ra file (dictionary.txt)\n";
    cout << "8. Doc tu dien tu file (dictionary.txt)\n";
    cout << "9. Nap du lieu mau thuat ngu tin hoc (20 tu)\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "===========================================================================\n";
}

int main() {
    HashTable ht;
    initTable(ht);
    loadFromFile(ht, DATA_FILE);

    while (true) {
        printMenu();
        int choice = readMenuChoice();

        if (choice == -1) {
            cout << "[Loi] Lua chon khong hop le! Vui long nhap so tu 0 den 9.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addWordUI(ht);
                break;
            case 2:
                searchWordUI(ht);
                break;
            case 3:
                updateWordUI(ht);
                break;
            case 4:
                deleteWordUI(ht);
                break;
            case 5:
                displayByLetter(ht);
                break;
            case 6:
                displayAll(ht);
                break;
            case 7:
                saveToFile(ht, DATA_FILE);
                break;
            case 8:
                loadFromFile(ht, DATA_FILE);
                break;
            case 9:
                seedSampleData(ht);
                break;
            case 0:
                saveToFile(ht, DATA_FILE);
                clearTable(ht);
                cout << "Tam biet! Da giai phong bo nho.\n";
                return 0;
            default:
                cout << "[Loi] Chuc nang khong ton tai! Vui long chon tu 0 den 9.\n";
                break;
        }
    }
}
