#include <bits/stdc++.h>
#define int long long
using namespace std;
double f(double x) {
    return x*x;
}
// 1. MIDPOINT RULE (Quy tac diem giua) - ban mo rong chia n doan
// I = h * [f(x0+h/2) + f(x1+h/2) + ... + f(x_{n-1}+h/2)]
double midpointRule(double a, double b, int n) {
    double h = (b - a)/n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        double xi  = a + i * h;
        double mid = xi + h / 2.0;
        sum = sum + f(mid);
    }
    return sum* h;
}
// 2. COMPOSITE TRAPEZOIDAL RULE.
// I = h/2 * (y0 + 2y1 + 2y2 + ... + 2y_{n-1} + yn)
double trapezoidalRule(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = f(a) + f(b);   // y0 + yn
    for (int i = 1; i < n; i++) {
        double xi = a + i * h;
        sum = sum + 2*f(xi);  // cac diem giua nhan 2
    }
    return sum *h / 2.0;
}
// 3. COMPOSITE SIMPSON 1/3 RULE
// I = h/3 * (y0 + 4y1 + 2y2 + 4y3 + ... + 4y_{n-1} + yn)
// Dieu kien: n phai la SO CHAN
double simpsonRule(double a, double b, int n) {
    if (n % 2 != 0) {
        n = n + 1;   // tu dong sua n thanh so chan
    }
    double h = (b - a) / n;
    double sum = f(a) + f(b);
    for (int i = 1; i < n; i++) {
        double xi = a + i*h;
        if (i % 2 == 1)
            sum = sum + 4*f(xi);   // chi so le -> trong so 4
        else
            sum = sum + 2*f(xi);   // chi so chan -> trong so 2
    }
    return sum * h / 3.0;
}
// 4. SIMPSON 3/8 RULE
// I = 3h/8 * (y0 + 3y1 + 3y2 + y3 + ...)
// Dieu kien: n phai chia het cho 3
double simpson38Rule(double a, double b, int n) {
    while (n % 3 != 0) {
        n = n + 1;   // tu dong sua n cho chia het cho 3
    }
    double h = (b - a)/n;
    double sum = f(a) + f(b);
    for (int i = 1; i < n; i++) {
        double xi = a + i*h;
        if (i % 3 == 0)
            sum = sum + 2*f(xi);   // boi cua 3 -> trong so 2
        else
            sum = sum + 3*f(xi);   // con lai -> trong so 3
    }
    return sum * 3.0 * h / 8.0;
}
// 5. ROMBERG METHOD.
// - Tinh Trapezoidal voi 2h va h
// - Ap dung 1 lan ngoai suy: I = A2 + (A2 - A1)/3   (giong cong thuc Simpson)
double rombergSimple(double a, double b, int n) {
    if (n % 2 != 0) n = n + 1;
    double A1 = trapezoidalRule(a, b, n/2);  // buoc nhay 2h
    double A2 = trapezoidalRule(a, b, n);       // buoc nhay h
    return A2 + (A2 - A1)/3.0;   // (2^2 - 1) = 3
}
// Ban day du hon: dung bang tam giac, lap lai nhieu muc
double rombergTable(double a, double b, int maxLevel) {
    double R[10][10];
    int n = 1;
    for (int k = 0; k < maxLevel; k++) {
        R[k][0] = trapezoidalRule(a, b, n);
        n = n * 2;
    }
    for (int j = 1; j < maxLevel; j++) {
        double factor = pow(4.0, j);
        for (int k = j; k < maxLevel; k++) {
            R[k][j] = R[k][j-1] + (R[k][j-1] - R[k-1][j-1]) / (factor - 1.0);
        }
    }
    return R[maxLevel-1][maxLevel-1];
}
// 6. ADAPTIVE SIMPSON
double adaptiveSimpsonHelper(double a, double b, double whole, double eps, int depth) {
    double mid = (a + b) / 2.0;
    double left  = (mid - a)/ 6.0*(f(a) + 4*f((a+mid)/2.0) + f(mid));
    double right = (b - mid)/ 6.0*(f(mid) + 4*f((mid+b)/2.0) + f(b));
    double sum2  = left + right;
    if (depth <= 0 || fabs(sum2 - whole) <= 15*eps) {
        return sum2 + (sum2 - whole)/15.0;
    }
    return adaptiveSimpsonHelper(a, mid, left, eps/2, depth-1) + adaptiveSimpsonHelper(mid, b, right, eps/2, depth-1);
}
double adaptiveSimpson(double a, double b, double eps) {
    double mid = (a + b)/2.0;
    double whole = (b - a)/ 6.0*(f(a) + 4*f(mid) + f(b));
    return adaptiveSimpsonHelper(a, b, whole, eps, 30);
}
// 7. GREGORY'S FORMULA.
double gregoryFormula(double a, double b, int n) {
    if (n < 4) n = 4;
    double h = (b - a) / n;
    double y[1000];
    for (int i = 0; i <= n; i++) {
        y[i] = f(a + i*h);
    }
    double trap = (y[0] + y[n]) / 2.0;
    for (int i = 1; i < n; i++) {
        trap = trap + y[i];
    }
    trap = trap * h;
    double dy0  = y[1] - y[0];
    double d2y0 = y[2] - 2*y[1] + y[0];
    double d3y0 = y[3] - 3*y[2] + 3*y[1] - y[0];
    double Nyn  = y[n] - y[n-1];
    double N2yn = y[n] - 2*y[n-1] + y[n-2];
    double N3yn = y[n] - 3*y[n-1] + 3*y[n-2] - y[n-3];
    double correction = -h/12.0*(Nyn - dy0) - h/24.0*(N2yn + d2y0) - 19.0*h/720.0*(N3yn - d3y0);
    return trap + correction;
}
// 8. MONTE CARLO INTEGRATION.
double monteCarlo(double a, double b, long N) {
    double sum = 0.0;
    for (long i = 0; i < N; i++) {
        double r  = (double)rand() / RAND_MAX;
        double xi = a + r*(b - a);
        sum = sum + f(xi);
    }
    return (b - a)*sum/N;
}
signed main() {
    double a = 0.0;
    double b = 3.0;
    int n = 10;
    cout << "Tich phan f(x) = x^2 tren [0, 3]\n";
    cout << "1. Midpoint Rule = " << midpointRule(a, b, n) << "\n";
    cout << "2. Trapezoidal Rule = " << trapezoidalRule(a, b, n) << "\n";
    cout << "3. Simpson 1/3 Rule = " << simpsonRule(a, b, n) << "\n";
    cout << "4. Simpson 3/8 Rule = " << simpson38Rule(a, b, n) << "\n";
    cout << "5. Romberg = " << rombergSimple(a, b, n) << "\n";
    cout << "5b. Romberg (table) = " << rombergTable(a, b, 6) << "\n";
    cout << "6. Adaptive Simpson = " << adaptiveSimpson(a, b, 1e-8) << "\n";
    cout << "7. Gregory's Formula = " << gregoryFormula(a, b, n) << "\n";
    cout << "8. Monte Carlo (1e6) = " << monteCarlo(a, b, 1000000) << "\n";
    return 0;
}
