#include <bits/stdc++.h>
#define int long long
using namespace std;

//Define f func
double f(double x) {
    return x * x;
}

void xuatDf(double (*f)(double), double xMin, double xMax) {
    cout << "Df: ";
    bool dangMo = false;
    double batDau = 0, dx = 0.01;
    for (double x = xMin; x <= xMax + 1e-9; x += dx) {
        bool check = isfinite(f(x)); // check inf (x/0) hoặc NaN (khi sqrt(x) tại -1)
        // Bắt đầu một khoảng xác định mới
        if (check && !dangMo){
            batDau = x; 
            dangMo = true; 
        }
        // Kết thúc một khoảng xác định
        if (!check && dangMo){
            cout << "[" << batDau << ", " << x - dx << "] ";
            dangMo = false;
        }
    }
    if (dangMo) cout << "[" << batDau << ", " << xMax << "]" << "\n";
}

void xuatRf(double (*f)(double), double xMin, double xMax) {
    set<double> R;
    double dx = 0.01;
    for (double x = xMin; x <= xMax + 1e-9; x += dx) {
        double val = f(x);
        if (isfinite(val)) //bo qua inf & NaN
            R.insert(round(val * 100) / 100);
    }
    cout << "Rf: [" << *R.begin() << ", " << *R.rbegin() << "]\n";
}

void xuatDay(double (*f)(double), int n0, int N) {
    vector<double> a;
    for (int n = n0; n <= N; n++)
        a.push_back(f(n));
    cout << "Day {a_n}: ";
    for (int i = 0; i < (int)a.size(); i++)
        cout << "a[" << n0 + i << "]=" << a[i] << " ";
}

signed main() {
    double xMin, xMax;
    cin >> xMin >> xMax;
    int n0, N;
    cin >> n0 >> N;
    xuatDf(f, xMin, xMax);
    xuatRf(f, xMin, xMax);
    xuatDay(f, n0, N);
    return 0;
}