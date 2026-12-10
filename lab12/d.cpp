#include <bits/stdc++.h>
#define ll long long
using namespace std;

const ll INF = INT_MAX;

int main() {

    int n;
    cin >> n;

    vector<ll> x(n + 2), y(n + 2);
    for (int i = 1; i <= n; i++)
        cin >> x[i] >> y[i];

    vector<ll> dist(n + 2, INF);
    vector<bool> used(n, false);

    dist[1] = 0;

    for (int it = 1; it <= n; it++) {
        int v = -1;
        for (int i = 1; i <= n; i++) {
            if (!used[i] && (v == -1 || dist[i] < dist[v]))
                v = i;
        }

        if (v == -1 || dist[v] == INF) break;

        used[v] = true;

        for (int to = 1; to <= n; to++) {
            if (used[to] || to == v) continue;
            ll w = abs(x[v] - x[to]) + abs(y[v] - y[to]);
            ll mx = max(dist[v], w);
            if (mx < dist[to])
                dist[to] = mx;
        }
    }

    if(dist[n] >= INT_MAX) cout << 0;
    else cout << dist[n];

    return 0;
}