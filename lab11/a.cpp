#include <bits/stdc++.h>
#define ll long long
using namespace std;

vector<int> nxt;

int find(int x) {
    int r = x;
    while(nxt[r] != r) r = nxt[r];
    while(nxt[x] != r) {
        int t = nxt[x];
        nxt[x] = r;
        x = t;
    }
    return r;
}

int main() {

    int n, m;
    cin >> n >> m;

    vector<tuple<int, int, int>> seg(m);
    nxt.resize(n+1);

    for(auto &[c, l, r] : seg) {
        cin >> l >> r >> c;
    }
    sort(seg.begin(), seg.end());

    for(int i = 1; i <= n; i++) nxt[i] = i;

    ll ans = 0;
    for(auto &[c, l, r] : seg) {
        int i = find(l);
        while(i < r) {
            ans += c;
            nxt[i] = i+1;
            i = find(i);
        }
    }

    cout << ans;

    return 0;
}