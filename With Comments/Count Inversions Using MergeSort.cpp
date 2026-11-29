#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
#define all(x) x.begin(),x.end()
#define allr(x) x.rbegin(),x.rend()
const ll MOD=1e9+7,INF=2e18;
void fastIO() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

ll merge_and_count(vector<ll>& a, vector<ll>& buf, ll l, ll mid, ll r) {
    ll i = l;       // pointer in left sorted half [l, mid]
    ll j = mid + 1; // pointer in right sorted half [mid + 1, r]
    ll k = l;       // pointer in auxiliary buffer `buf`
    ll inv = 0;

    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            buf[k++] = a[i++];
        } else {
            buf[k++] = a[j++];
            inv += (mid - i + 1); // all remaining elements a[i..mid] exceed a[j]
        }
    }

    while (i <= mid) buf[k++] = a[i++];
    while (j <= r) buf[k++] = a[j++];

    for (ll idx = l; idx <= r; idx++) {
        a[idx] = buf[idx];
    }

    return inv;
}

ll count_inversions_rec(vector<ll>& a, vector<ll>& buf, ll l, ll r) {
    if (l >= r) return 0;

    ll mid = l + (r - l) / 2;
    ll inv = 0;
    inv += count_inversions_rec(a, buf, l, mid);
    inv += count_inversions_rec(a, buf, mid + 1, r);
    inv += merge_and_count(a, buf, l, mid, r);
    return inv;
}

ll count_inversions(vector<ll>& a) {
    if (a.empty()) return 0;
    vector<ll> buf(a.size());
    return count_inversions_rec(a, buf, 0, static_cast<ll>(a.size()) - 1);
}

void preCompute() {
}

void solve() {
    ll n;
    cin >> n;

    vector<ll> a(n);
    for (ll i = 0; i < n; i++) cin >> a[i];

    cout << count_inversions(a) << '\n';
}

int main() {
    fastIO();
    preCompute();
    ll TestCases=1;
    //cin>>TestCases;
    while(TestCases--) {
        solve();
    }
}
