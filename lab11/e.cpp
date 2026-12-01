#include <bits/stdc++.h>
using namespace std;

const int N = 200001;
int p[N], r[N];

int find_set(int v) {
    if (v == p[v]) return v;
    return p[v] = find_set(p[v]);
}

void make_set(int v) {
    p[v] = v;
    r[v] = 0;
}

bool union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a == b) return false;
    if (r[a] < r[b]) swap(a, b);
    p[b] = a;                    
    if (r[a] == r[b]) r[a]++;
    return true;
}

int main() {

    int n, m;
    cin >> n >> m;

    vector<vector<int>> g(n+1);
    for(int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    for (int v = 1; v <= n; v++)
        make_set(v);

    int comps = 0;
    vector<int> ans(n+1);
    vector<bool> alive(n+1, false);

    for(int i = n; i >= 1; i--) {
        ans[i] = comps;
        alive[i] = true;
        comps++;

        for(int v : g[i]) {
            if(alive[v]) {
                if(union_sets(i, v))
                    comps--;
            }
        }
    }

    for(int i = 1; i <= n; i++) cout << ans[i] << '\n';

    return 0;
}