#include "chains.h"
#include <numeric>
#include <array>
#include <stdexcept>
using namespace std;

constexpr int M = 101;
using Order = array<int, M>;
Order shifts;

int indexOf(int x, int i, int method) {
    int delta = i;
    if (method == 1 || method == 4) {
        int j = i <= 50 ? i : i - 50;
        delta = (i <= 50 ? 1 : 2) * j * j;
    }
    if (method == 2) delta = shifts[i];
    if (method == 3 || method == 5) delta = i * (1 + x % 100);
    return (x % M + delta) % M;
}

struct OpenTable {
    int method;
    Order keys, rank{};
    OpenTable(int m) : method(m) { keys.fill(-1); }

    bool insert(int x) {
        for (int i = 0; i < M; i++) {
            int p = indexOf(x, i, method);
            if (keys[p] == -1) {
                keys[p] = x;
                rank[p] = i;
                return true;
            }
            if (keys[p] == x) return true;
            if (method >= 4 && keys[p] > x) {
                swap(keys[p], x);
                swap(rank[p], i);
            }
        }
        return false;
    }

    int probes(int x, bool expected) const {
        for (int i = 0; i < M; i++) {
            int y = keys[indexOf(x, i, method)];
            if (y == x || y == -1 || (method >= 4 && y > x)) {
                if ((y == x) != expected) throw logic_error("search");
                return i + 1;
            }
        }
        if (expected) throw logic_error("lost key");
        return M;
    }
};

int main() {
    mt19937 gen(42);
    iota(shifts.begin(), shifts.end(), 0);
    shuffle(shifts.begin() + 1, shifts.end(), gen);
    for (int m = 0; m < 6; m++) {
        OpenTable test(m);
        for (int x = 101; x >= 1; x--) {
            set<int> seen;
            for (int i = 0; i < M; i++) seen.insert(indexOf(x, i, m));
            if (seen.size() != M || !test.insert(101 * x))
                throw logic_error("coverage");
        }
        for (int x = 1; x <= 101; x++) test.probes(101 * x, true);
    }
    cout << fixed << setprecision(4);
    cout << "type,n,method,hit,miss\n";
    for (int group : {0, 1}) {
        for (int n = 50; n <= (group ? 90 : 250); n += group ? 10 : 50) {
            double hit[6]{}, miss[6]{};
            for (int trial = 0; trial < 100; trial++) {
                set<int> all;
                vector<int> a, b;
                while (int(all.size()) < 2 * n) {
                    int x = 1 + gen() % 1000000;
                    if (all.insert(x).second)
                        (int(a.size()) < n ? a : b).push_back(x);
                }
                if (!group) {
                    ChainingTable u;
                    SortedChainingTable s;
                    for (int x : a) { u.insert(x); s.insert(x); }
                    for (int x : a) { hit[0] += u.search(x); hit[1] += s.search(x); }
                    for (int x : b) { miss[0] += u.search(x); miss[1] += s.search(x); }
                } else {
                    for (int m = 0; m < 6; m++) {
                        OpenTable t(m);
                        for (int x : a) if (!t.insert(x)) throw logic_error("full");
                        for (int x : a) hit[m] += t.probes(x, true);
                        for (int x : b) miss[m] += t.probes(x, false);
                    }
                }
            }
            for (int m = 0; m < (group ? 6 : 2); m++)
                cout << (group ? "open" : "chain") << "," << n << "," << m
                     << "," << hit[m]/(100*n) << "," << miss[m]/(100*n) << '\n';
        }
    }
}
