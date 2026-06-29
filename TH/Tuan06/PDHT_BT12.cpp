#include <bits/stdc++.h>
using namespace std;

// Gsu ham f(x) = x^2
double f_example(double x) {
    return x * x;
}
// Gsu day x_n = x_0 + 1/(n+1) (dam bao x_n khac x_0 voi moi n)
double g_x0;
double x_sequence_example(int n) {
    return g_x0 + 1.0 / (n + 1.0);
}
// Nhan vao m, x0, con tro ham f, con tro ham x_seq va so luong phan tu muon in ra (limit)
void calculateDifferenceQuotient(int m, double x0, double (*f)(double), double (*x_seq)(int), int limit) {
    double f_x0 = f(x0);
    // Chay tu n = m den m + limit
    for (int n = m; n < m + limit; ++n) {
        double xn = x_seq(n);
        // Dieu kien bat buoc: x_n phai khac x_0
        if (xn == x0) {
            cout << "Tai n = " << n << ": Loi! x_" << n << " bang x_0. Bo qua." << endl;
            continue;
        }
        // Tinh ( f(x_n) - f(x_0) ) / ( x_n - x_0 )
        double result = (f(xn) - f_x0) / (xn - x0);
        cout << "n = " << n << " | x_" << n << " = " << xn << " | Gia tri bieu thuc = " << result << endl;
    }
}

int main() {
    int m;
    int limit = 10; // gioi han tinh 10 ptu dau
    cout << "Nhap gia tri m (m >= 0): ";
    cin >> m;
    // Check dieu kien m >= 0 theo de bai
    if (m < 0) {
        cout << "Loi: m phai la so nguyen khong am!" << endl;
        return 1;
    }
    cout << "Nhap gia tri x0: ";
    cin >> g_x0;
    // Truyen ham f_example va x_sequence_example vao ham tinh toan
    calculateDifferenceQuotient(m, g_x0, f_example, x_sequence_example, limit);
    
    return 0;
}