#include <bits/stdc++.h>
#define int long long
using namespace std;
double a(int m, int n) {
    return 1.0 / (n-5);
}
void find_sup_inf(int m, double &sup, double &inf, int limit = 2000000) {
    sup = -1e18;
    inf = 1e18;  
    for (int n = m; n <= m + limit; ++n) {
        double cur = a(m, n);
        if (isnan(cur) || isinf(cur)) continue;
        sup = max(sup, cur);
        inf = min(inf, cur);
    }
}
signed main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    int m; 
    cin >> m;
    double sup, inf;
    find_sup_inf(m, sup, inf);
    cout << fixed << setprecision(6);
    cout << "Supremum: " << sup << "\n";
    cout << "Infimum: " << inf << "\n";
    return 0;
}