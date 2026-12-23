#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cctype>
#include <cstdlib>
using namespace std;

struct Parcel {
    string code;
    string sender;
    string status;
    int    binId;
    double weight;
};

struct ScanRecord {
    string code;
    int    binId;
};

struct QNode {
    string code;
    QNode* next;
};

struct Bin {
    int    id;
    string city;
    int    capacity;
    int    count;
    Bin*   next;
};

struct TNode {
    Parcel data;
    TNode* left;
    TNode* right;
};

const int STACK_CAP = 10;
ScanRecord stackData[STACK_CAP];
int stackTop = -1;

bool stackIsEmpty() { return stackTop == -1; }
bool stackIsFull()  { return stackTop == STACK_CAP - 1; }
int  stackSize()    { return stackTop + 1; }

bool stackPush(const ScanRecord& r) {
    if (stackIsFull()) return false;
    stackData[++stackTop] = r;
    return true;
}

bool stackPop(ScanRecord& r) {
    if (stackIsEmpty()) return false;
    r = stackData[stackTop--];
    return true;
}

bool stackPeek(ScanRecord& r) {
    if (stackIsEmpty()) return false;
    r = stackData[stackTop];
    return true;
}

void stackDropOldest() {
    if (stackIsEmpty()) return;
    for (int i = 0; i < stackTop; i++)
        stackData[i] = stackData[i + 1];
    stackTop--;
}

void stackDisplay() {
    if (stackIsEmpty()) {
        cout << "  (no scans)\n";
        return;
    }
    for (int i = stackTop; i >= 0; i--) {
        cout << "  " << (i == stackTop ? "TOP -> " : "       ")
             << stackData[i].code << " (bin " << stackData[i].binId << ")\n";
    }
}

QNode* qFront = NULL;
QNode* qRear  = NULL;
int    qCount = 0;

bool queueIsEmpty() { return qCount == 0; }
int  queueSize()    { return qCount; }

void enqueue(const string& code) {
    QNode* n = new QNode;
    n->code = code;
    n->next = NULL;

    if (qRear == NULL) qFront = n;
    else               qRear->next = n;

    qRear = n;
    qCount++;
}

bool dequeue(string& code) {
    if (qFront == NULL) return false;

    QNode* t = qFront;
    code   = t->code;
    qFront = t->next;
    if (qFront == NULL) qRear = NULL;

    delete t;
    qCount--;
    return true;
}

bool queueFront(string& code) {
    if (qFront == NULL) return false;
    code = qFront->code;
    return true;
}

void queueRemoveCode(const string& code) {
    QNode* prev = NULL;
    QNode* cur  = qFront;

    while (cur != NULL && cur->code != code) {
        prev = cur;
        cur  = cur->next;
    }
    if (cur == NULL) return;

    if (prev == NULL) qFront = cur->next;
    else              prev->next = cur->next;

    if (cur == qRear) qRear = prev;

    delete cur;
    qCount--;
}

void queueDisplay() {
    if (queueIsEmpty()) {
        cout << "  (queue is empty)\n";
        return;
    }
    int pos = 1;
    for (QNode* c = qFront; c != NULL; c = c->next) {
        cout << "  " << pos++ << ". " << c->code
             << (c == qFront ? "   <- FRONT" : "") << "\n";
    }
}

Bin* binHead  = NULL;
int  binTotal = 0;

bool binIsEmpty() { return binHead == NULL; }

Bin* binFind(int id) {
    for (Bin* c = binHead; c != NULL; c = c->next) {
        if (c->id == id) return c;
    }
    return NULL;
}

void binInsert(int id, const string& city, int capacity) {
    Bin* n = new Bin;
    n->id       = id;
    n->city     = city;
    n->capacity = capacity;
    n->count    = 0;
    n->next     = NULL;

    if (binHead == NULL) {
        binHead = n;
    } else {
        Bin* c = binHead;
        while (c->next != NULL) c = c->next;
        c->next = n;
    }
    binTotal++;
}

void binRemove(int id) {
    Bin* prev = NULL;
    Bin* cur  = binHead;

    while (cur != NULL && cur->id != id) {
        prev = cur;
        cur  = cur->next;
    }
    if (cur == NULL) return;

    if (prev == NULL) binHead = cur->next;
    else              prev->next = cur->next;

    delete cur;
    binTotal--;
}

void binDisplay() {
    if (binIsEmpty()) {
        cout << "  (no bins)\n";
        return;
    }
    cout << "  " << left << setw(6) << "BinID" << setw(14) << "City"
         << setw(10) << "Capacity" << "Used\n";

    for (Bin* c = binHead; c != NULL; c = c->next) {
        cout << "  " << left << setw(6) << c->id << setw(14) << c->city
             << setw(10) << c->capacity << c->count
             << (c->count >= c->capacity ? "  FULL" : "") << "\n";
    }
}

TNode* root = NULL;
int parcelCount = 0;

void printParcelHeader() {
    cout << "  " << left << setw(8) << "Code" << setw(10) << "Sender"
         << setw(6) << "Bin" << setw(9) << "Weight" << "Status\n";
}

void printParcelRow(const Parcel& p) {
    cout << "  " << left << setw(8) << p.code << setw(10) << p.sender
         << setw(6) << p.binId
         << setw(9) << fixed << setprecision(1) << p.weight
         << p.status << "\n";
}

bool bstIsEmpty() { return root == NULL; }

TNode* bstInsertRec(TNode* n, const Parcel& p, bool& ok) {
    if (n == NULL) {
        n = new TNode;
        n->data  = p;
        n->left  = NULL;
        n->right = NULL;
        ok = true;
    }
    else if (p.code < n->data.code) n->left  = bstInsertRec(n->left,  p, ok);
    else if (p.code > n->data.code) n->right = bstInsertRec(n->right, p, ok);
    else                            ok = false;
    return n;
}

bool bstInsert(const Parcel& p) {
    bool ok = false;
    root = bstInsertRec(root, p, ok);
    if (ok) parcelCount++;
    return ok;
}

TNode* bstRemoveRec(TNode* n, const string& code, bool& ok) {
    if (n == NULL) {
        ok = false;
        return NULL;
    }

    if (code < n->data.code) {
        n->left = bstRemoveRec(n->left, code, ok);
    }
    else if (code > n->data.code) {
        n->right = bstRemoveRec(n->right, code, ok);
    }
    else {
        ok = true;

        if (n->left == NULL) {
            TNode* t = n->right;
            delete n;
            return t;
        }
        if (n->right == NULL) {
            TNode* t = n->left;
            delete n;
            return t;
        }

        TNode* s = n->right;
        while (s->left != NULL) s = s->left;

        n->data = s->data;
        bool dummy;
        n->right = bstRemoveRec(n->right, s->data.code, dummy);
    }
    return n;
}

bool bstRemove(const string& code) {
    bool ok = false;
    root = bstRemoveRec(root, code, ok);
    if (ok) parcelCount--;
    return ok;
}

Parcel* bstSearch(const string& code) {
    TNode* cur = root;
    while (cur != NULL) {
        if (code == cur->data.code) return &cur->data;
        cur = (code < cur->data.code) ? cur->left : cur->right;
    }
    return NULL;
}

void bstShowRec(TNode* n, bool pre) {
    if (n == NULL) return;

    if (pre) printParcelRow(n->data);
    bstShowRec(n->left, pre);
    if (!pre) printParcelRow(n->data);
    bstShowRec(n->right, pre);
}

void bstShow(bool pre) { bstShowRec(root, pre); }

void bstFillRec(TNode* n, Parcel arr[], int& i) {
    if (n == NULL) return;

    bstFillRec(n->left, arr, i);
    arr[i++] = n->data;
    bstFillRec(n->right, arr, i);
}

void bstFillArray(Parcel arr[]) {
    int i = 0;
    bstFillRec(root, arr, i);
}

int bstCountBinRec(TNode* n, int binId) {
    if (n == NULL) return 0;
    return (n->data.binId == binId)
         + bstCountBinRec(n->left, binId)
         + bstCountBinRec(n->right, binId);
}

int bstCountForBin(int binId) { return bstCountBinRec(root, binId); }

void bstFree(TNode* n) {
    if (n == NULL) return;
    bstFree(n->left);
    bstFree(n->right);
    delete n;
}

void cleanup() {
    string t;
    while (dequeue(t)) {}

    while (binHead != NULL) {
        Bin* b = binHead;
        binHead = binHead->next;
        delete b;
    }

    bstFree(root);
    root = NULL;
}

void insertionSortByWeight(Parcel arr[], int n) {
    for (int i = 1; i < n; i++) {
        Parcel key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j].weight > key.weight) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        cleanup();
        exit(0);
    }
    return s;
}

int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        istringstream iss(readLine(prompt));
        int v;
        if (iss >> v && (iss >> ws).eof() && v >= lo && v <= hi) return v;
        cout << "  Enter a whole number from " << lo << " to " << hi << ".\n";
    }
}

double readWeight(const string& prompt) {
    while (true) {
        istringstream iss(readLine(prompt));
        double v;
        if (iss >> v && (iss >> ws).eof() && v > 0) return v;
        cout << "  Enter a number greater than 0.\n";
    }
}

string readWord(const string& prompt, bool upper = false) {
    while (true) {
        string s = readLine(prompt);
        bool ok = !s.empty();

        for (size_t i = 0; i < s.size(); i++) {
            if (isspace((unsigned char)s[i])) ok = false;
            if (upper) s[i] = (char)toupper((unsigned char)s[i]);
        }

        if (ok) return s;
        cout << "  Enter one word with no spaces.\n";
    }
}

void addBin() {
    int id = readInt("Bin ID (1-999): ", 1, 999);
    if (binFind(id) != NULL) {
        cout << "  Bin already exists.\n";
        return;
    }

    string city = readWord("City: ");
    int cap = readInt("Capacity (1-100): ", 1, 100);

    binInsert(id, city, cap);
    cout << "  Bin " << id << " added.\n";
}

void removeBin() {
    int id = readInt("Bin ID to remove: ", 1, 999);

    if (binFind(id) == NULL) {
        cout << "  Bin not found.\n";
        return;
    }
    if (bstCountForBin(id) > 0) {
        cout << "  Parcels are still assigned to this bin.\n";
        return;
    }

    binRemove(id);
    cout << "  Bin removed.\n";
}

bool addParcel(const string& code, const string& sender, int binId, double weight) {
    if (binFind(binId) == NULL) return false;

    Parcel p = { code, sender, "Waiting", binId, weight };
    if (!bstInsert(p)) return false;

    enqueue(code);
    return true;
}

void registerParcel() {
    if (binIsEmpty()) {
        cout << "  Add a bin first.\n";
        return;
    }

    string code = readWord("Tracking code: ", true);
    if (bstSearch(code) != NULL) {
        cout << "  Code already exists.\n";
        return;
    }

    string sender = readWord("Sender: ");
    binDisplay();

    int binId = readInt("Destination bin ID: ", 1, 999);
    if (binFind(binId) == NULL) {
        cout << "  Bin does not exist.\n";
        return;
    }

    addParcel(code, sender, binId, readWeight("Weight (kg): "));
    cout << "  Parcel queued (position " << queueSize() << ").\n";
}

bool sortNext() {
    string code;
    if (!dequeue(code)) {
        cout << "  Queue is empty.\n";
        return false;
    }

    Parcel* p = bstSearch(code);
    Bin*    b = binFind(p->binId);

    if (b->count >= b->capacity) {
        cout << "  Bin " << b->id << " is FULL. " << code
             << " sent to back of queue.\n";
        enqueue(code);
        return false;
    }

    b->count++;
    p->status = "Sorted";

    ScanRecord r = { code, b->id };
    if (stackIsFull()) {
        cout << "  (Scan history full - oldest scan forgotten)\n";
        stackDropOldest();
    }
    stackPush(r);

    cout << "  " << code << " sorted into bin " << b->id
         << " (" << b->city << ").\n";
    return true;
}

void sortAll() {
    int n = queueSize();
    int sorted = 0;

    for (int i = 0; i < n; i++) {
        if (sortNext()) sorted++;
    }
    cout << "  " << sorted << " sorted, " << (n - sorted) << " held back.\n";
}

void undoLastScan() {
    ScanRecord r;
    if (!stackPop(r)) {
        cout << "  No scans to undo.\n";
        return;
    }

    Bin*    b = binFind(r.binId);
    Parcel* p = bstSearch(r.code);

    if (b != NULL && b->count > 0) b->count--;
    if (p != NULL) p->status = "Waiting";

    enqueue(r.code);
    cout << "  Undid scan of " << r.code << ". Back in the queue.\n";
}

void viewScans() {
    cout << "-- Recent scans (" << stackSize() << " of " << STACK_CAP << " stored) --\n";

    ScanRecord r;
    if (stackPeek(r))
        cout << "  Most recent scan: " << r.code << " -> bin " << r.binId << "\n";

    stackDisplay();
}

void viewQueue() {
    cout << "-- Parcels waiting (" << queueSize() << ") --\n";

    string code;
    if (queueFront(code))
        cout << "  Next to be sorted: " << code << "\n";

    queueDisplay();
}

void searchParcel() {
    Parcel* p = bstSearch(readWord("Tracking code: ", true));
    if (p == NULL) {
        cout << "  Parcel not found.\n";
        return;
    }
    printParcelHeader();
    printParcelRow(*p);
}

Parcel* findWaiting() {
    Parcel* p = bstSearch(readWord("Tracking code: ", true));

    if (p == NULL) {
        cout << "  Parcel not found.\n";
    }
    else if (p->status != "Waiting") {
        cout << "  Undo its scan first.\n";
        p = NULL;
    }
    return p;
}

void updateParcel() {
    Parcel* p = findWaiting();
    if (p == NULL) return;

    cout << "  1. Change bin   2. Change weight\n";

    if (readInt("Choice: ", 1, 2) == 1) {
        binDisplay();
        int id = readInt("New bin ID: ", 1, 999);
        if (binFind(id) == NULL) {
            cout << "  Bin does not exist.\n";
            return;
        }
        p->binId = id;
    } else {
        p->weight = readWeight("New weight (kg): ");
    }
    cout << "  Updated.\n";
}

void deleteParcel() {
    Parcel* p = findWaiting();
    if (p == NULL) return;

    string code = p->code;
    queueRemoveCode(code);
    bstRemove(code);
    cout << "  Deleted " << code << ".\n";
}

void displayParcels() {
    if (bstIsEmpty()) {
        cout << "  No parcels.\n";
        return;
    }

    cout << "  1. Inorder   2. Preorder\n";
    bool pre = (readInt("Choice: ", 1, 2) == 2);

    printParcelHeader();
    bstShow(pre);
}

void showSortedByWeight() {
    if (bstIsEmpty()) {
        cout << "  No parcels.\n";
        return;
    }

    int n = parcelCount;
    Parcel* arr = new Parcel[n];
    bstFillArray(arr);
    insertionSortByWeight(arr, n);

    printParcelHeader();
    for (int i = 0; i < n; i++) printParcelRow(arr[i]);

    delete[] arr;
}

void showStatus() {
    cout << "  Parcels: " << parcelCount
         << "   Waiting: " << queueSize()
         << "   Scans: "   << stackSize()
         << "   Bins: "    << binTotal << "\n";
    binDisplay();
}

void loadSampleData() {
    binInsert(1, "Cairo",      3);
    binInsert(2, "Giza",       2);
    binInsert(3, "Alexandria", 3);

    addParcel("P105", "Omar", 1, 2.5);
    addParcel("P101", "Sara", 2, 1.2);
    addParcel("P108", "Mona", 3, 5.0);
    addParcel("P103", "Ali",  2, 0.8);
    addParcel("P107", "Nour", 2, 3.3);
    addParcel("P102", "Hany", 1, 4.1);

    cout << "  Sample data loaded (bins 1-3 and 6 parcels).\n";
}

int main() {
    int c;
    do {
        cout << "\n=========== COURIER SORTING HUB ===========\n"
             << " 1. Add bin                9. View queue\n"
             << " 2. Remove bin            10. Search parcel\n"
             << " 3. Display bins          11. Update parcel\n"
             << " 4. Register parcel       12. Delete parcel\n"
             << " 5. Sort next parcel      13. Display parcels\n"
             << " 6. Sort all parcels      14. Sort by weight\n"
             << " 7. Undo last scan        15. Hub status\n"
             << " 8. View scans            16. Load sample data\n"
             << " 0. Exit\n";

        c = readInt("Choice: ", 0, 16);
        cout << "\n";

        switch (c) {
            case 1:  addBin();             break;
            case 2:  removeBin();          break;
            case 3:  binDisplay();         break;
            case 4:  registerParcel();     break;
            case 5:  sortNext();           break;
            case 6:  sortAll();            break;
            case 7:  undoLastScan();       break;
            case 8:  viewScans();          break;
            case 9:  viewQueue();          break;
            case 10: searchParcel();       break;
            case 11: updateParcel();       break;
            case 12: deleteParcel();       break;
            case 13: displayParcels();     break;
            case 14: showSortedByWeight(); break;
            case 15: showStatus();         break;
            case 16: loadSampleData();     break;
        }
    } while (c != 0);

    cleanup();
    cout << "Goodbye!\n";
    return 0;
}
