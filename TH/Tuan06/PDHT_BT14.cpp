#include <bits/stdc++.h>
using namespace std;
// Ham mau de test
double f_example(double x) {
    return x * x * x; // f(x) = x^3
}
double df_example(double x) {
    return 3.0 * x * x; // f'(x) = 3x^2
}
// Ham kiem tra xem mot gia tri delta cu the co thoa man khong
bool check_delta(double (*f)(double), double L, double x0, double delta, double eps) {
    int steps = 200; // chia nho doan delta ra 200 phan de ktra

    for (int i = 1; i <= steps; ++i) {
        double t = delta * i / steps; //khoang cach t tinh tu x_0
        //tinh thuong so sai phan ben phai va trai cua x_0
        double qp = (f(x0 + t) - f(x0)) / t;
        double qm = (f(x0 - t) - f(x0)) / (-t);
        // Ktra chenh lech giua thuong so sai phan va L lon hon epsilon
        if (abs(qp - L) > eps || abs(qm - L) > eps) {
            return false;
        }
    }
    return true;
}
int main() {
    double x0, eps;
    cout << "Nhap x0: ";
    cin >> x0;
    cout << "Nhap epsilon (> 0): ";
    cin >> eps;
    if (eps <= 0) {
        cout << "Epsilon phai la so duong!\n";
        return 1;
    }
    // Khai bao con tro ham tro vao f va f'
    double (*ptr_f)(double) = f_example;
    double (*ptr_df)(double) = df_example;
    double L = ptr_df(x0);
    double delta = 1.0;
    while (delta > 1e-9) {
        if (check_delta(ptr_f, L, x0, delta, eps)) break;
        delta = delta / 2.0;
    }
    /*
        delta thoat while loop da hop le, con delta*2 vua bi loai ngay truoc do
        Binary search giua 2 gia tri nay de delta sat bien hon, thay vi chap nhan luon moc chia doi.
    */
    double lo = delta, hi = delta * 2.0;
    if (!check_delta(ptr_f, L, x0, hi, eps)) {
        for (int it = 0; it < 30; ++it) {
            double mid = (lo + hi) / 2.0;
            if (check_delta(ptr_f, L, x0, mid, eps)) lo = mid;
            else hi = mid;
        }
        delta = lo;
    }
    cout << "Gia tri dao ham L = " << L << "\n";
    if (delta > 1e-9) {
        cout << "delta_epsilon = " << delta << "\n";
    } else {
        cout << "Khong tim duoc delta phu hop.\n";
    }
    return 0;
}