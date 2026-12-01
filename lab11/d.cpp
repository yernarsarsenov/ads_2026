#include <bits/stdc++.h>
using namespace std;

const int n = 51;
vector<int> p(n), r(n);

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

    int n;
    cin >> n;

    vector<tuple<int, int, int>> edges;
    vector<vector<int>> matrix(n+1, vector<int> (n));
    
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }

    for(int i = 0; i < n; i++) {
        for(int j = i+1; j < n; j++) {
            edges.push_back({matrix[i][j], i, j});
        }
    }

    sort(edges.begin(), edges.end());

    for(int i = 1; i <= n; i++) make_set(i);

    int ans = 0;
    vector<tuple<int, int, int>> mst;

    for(auto &[w, u, v] : edges) {
        if(find_set(u) != find_set(v)) {
            union_sets(u, v);
            ans += w;
            mst.push_back({w, u, v});
        }
        if(mst.size() == n-1) break;
    }

    cout << ans;

    return 0;
}