#include <bits/stdc++.h>
using namespace std;

namespace LIST {

struct NODE {
    int val;
    NODE* prev;
    NODE* next;
};

static NODE *head = nullptr, *tail = nullptr;
static int len = 0;

static NODE* new_node(int x) {
    NODE* p = new NODE;
    p->val = x;
    p->prev = p->next = nullptr;
    return p;
}

void Pre() {
    head = tail = nullptr;
    len = 0;
}

// Move to node at index i (0-based). Returns nullptr if i out of range.
NODE* move(int i) {
    if (i < 0 || i >= len) return nullptr;
    // choose direction
    if (i <= len / 2) {
        NODE* cur = head;
        for (int k = 0; k < i; ++k) cur = cur->next;
        return cur;
    } else {
        NODE* cur = tail;
        for (int k = len - 1; k > i; --k) cur = cur->prev;
        return cur;
    }
}

// Insert value x so that it becomes at position i (0..len)
void insert(int i, int x) {
    // assume caller guarantees valid i in [0, len]
    NODE* node = new_node(x);
    if (len == 0) {
        head = tail = node;
        len = 1;
        return;
    }
    if (i == 0) {
        node->next = head;
        head->prev = node;
        head = node;
    } else if (i == len) {
        node->prev = tail;
        tail->next = node;
        tail = node;
    } else {
        NODE* at = move(i); // existing node currently at index i
        // insert before 'at'
        NODE* pr = at->prev;
        node->prev = pr;
        node->next = at;
        pr->next = node;
        at->prev = node;
    }
    ++len;
}

// Remove node at index i (0..len-1). Assumes valid.
void remove(int i) {
    if (len == 0) return;
    NODE* target = move(i);
    if (!target) return;
    NODE* pr = target->prev;
    NODE* nx = target->next;
    if (pr) pr->next = nx; else head = nx;
    if (nx) nx->prev = pr; else tail = pr;
    delete target;
    --len;
}

int Get_length() { return len; }

int Query(int i) {
    NODE* p = move(i);
    if (!p) return -1;
    return p->val;
}

void Print() {
    if (len == 0) {
        cout << -1 << '\n';
        return;
    }
    NODE* cur = head;
    bool first = true;
    while (cur) {
        if (!first) cout << ' ';
        cout << cur->val;
        first = false;
        cur = cur->next;
    }
    cout << '\n';
}

void Clear() {
    NODE* cur = head;
    while (cur) {
        NODE* nx = cur->next;
        delete cur;
        cur = nx;
    }
    head = tail = nullptr;
    len = 0;
}

} // namespace LIST

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    LIST::Pre();
    for (int _ = 0; _ < n; ++_) {
        int op; cin >> op;
        if (op == 0) {
            cout << LIST::Get_length() << '\n';
        } else if (op == 1) {
            int p, x; cin >> p >> x;
            LIST::insert(p, x);
        } else if (op == 2) {
            int p; cin >> p;
            cout << LIST::Query(p) << '\n';
        } else if (op == 3) {
            int p; cin >> p;
            LIST::remove(p);
        } else if (op == 4) {
            LIST::Print();
        }
    }
    LIST::Clear();
    return 0;
}

