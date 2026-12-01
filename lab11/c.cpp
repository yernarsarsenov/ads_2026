#include <bits/stdc++.h>
using namespace std;

const int n = 101;
int p[n], r[n];

void make_set(int v) {
    p[v] = v;
    r[v] = 0;
}

int find_set(int v) {
    if (v == p[v]) return v;
    return p[v] = find_set(p[v]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a == b) return;
    if (r[a] < r[b]) swap(a, b);
    p[b] = a;
    if (r[a] == r[b]) r[a]++;
}

int main() {

    int n, m, x, y, a, b, c;
    cin >> n >> m >> x >> y;
    string s;
    vector<tuple<int, int, int>> edges;
    
    for(int i = 0; i < m; i++) {
        cin >> s >> a >> b >> c;
        if(s == "big") {
            edges.push_back({c*x, a, b});
        }
        else if(s == "small") {
            edges.push_back({c*y, a, b});
        }
        else {
            edges.push_back({min(c*y, c*x), a, b});
        }
    }

    sort(edges.begin(), edges.end());
    for (int v = 0; v < n; v++) make_set(v);

    int mst_cost = 0;
    vector<tuple<int, int, int>> mst;

    for (auto &[w, a, b] : edges) {
        if (find_set(a) != find_set(b)) { 
            union_sets(a, b);
            mst.push_back({w, a, b});
            mst_cost += w;
        }
        if (mst.size() == n - 1) break;
    }

    cout << mst_cost;
    
    return 0;
}