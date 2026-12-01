#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main() {

    int n;
    cin >> n;
    vector<int> a(n);

    for(int &x : a) cin >> x;

    sort(a.begin(), a.end());

    int mn = a[0];
    ll ans = 0;

    for(int i = 1; i < n; i++)
        ans += (a[0] + a[i]);

    cout << ans;

    return 0;
}