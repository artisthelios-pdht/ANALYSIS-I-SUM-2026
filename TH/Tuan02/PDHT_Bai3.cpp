#include<bits/stdc++.h>
using namespace std;

/*
    Tim N cuoi cung khong thoa dieu kien |a_i - L| <= epsilon
*/
int findConvergenceN(vector<double>a, double L, double epsilon) {
    int n = a.size();
    int last = -1;
    for (int i = 0; i < n; ++i) {
        if (abs(a[i] - L) > epsilon) {
            last = i;
        }
    }
    int N = last + 1;
    if (N < n) return N;
    return -1; 
}

int main() {
    vector<double> a;
    for (int i = 1; i <= 20; ++i) {
        a.push_back(1.0 / i);
    }
    double L = 0.0;
    double epsilon = 0.15;
    int N = findConvergenceN(a, L, epsilon);
    if (N != -1) {
        cout << "Day eventually " << epsilon << "-close voi L = " << L << endl;
        cout << "Chi so N dau tien thoa man: " << N << endl;
        cout << "Gia tri tai do: a[" << N << "] = " << a[N] << endl;
    } else {
        cout << "Day chua hoi tu ve L trong pham vi sai so epsilon cho phep." << endl;
    }
    return 0;
}