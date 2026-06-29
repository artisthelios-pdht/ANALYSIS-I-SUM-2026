#include <bits/stdc++.h>
#define int long long
using namespace std;

/*
    BT15: Numerical Differentiation dùng con trỏ hàm
    Nguồn:  Scheid (1989) - Schaum's Outline, Chapter 13
            Wikipedia - Numerical differentiation

    Quy ước: f là con trỏ hàm double(*)(double)
            h là bước nhảy
            x là điểm cần tính đạo hàm
*/

typedef double (*FuncPtr)(double);

// 4 CÔNG THỨC TỪ SCHEID

// (1) Sai phân tiến - Forward difference
// f'(x) ≈ [f(x+h) - f(x)] / h
double forwardDiff(FuncPtr f, double x, double h) {
    return (f(x + h) - f(x)) / h;
}

// (2) Sai phân lùi - Backward difference
// f'(x) ≈ [f(x) - f(x-h)] / h
double backwardDiff(FuncPtr f, double x, double h) {
    return (f(x) - f(x - h)) / h;
}

// (3) Sai phân hướng tâm bậc 1 - Central difference (1st derivative)
// f'(x) ≈ [f(x+h) - f(x-h)] / (2h)
double centralDiff1(FuncPtr f, double x, double h) {
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

// (4) Sai phân hướng tâm bậc 2 - Central difference (2nd derivative)
// f''(x) ≈ [f(x+h) - 2f(x) + f(x-h)] / h^2
double centralDiff2(FuncPtr f, double x, double h) {
    return (f(x + h) - 2.0 * f(x) + f(x - h)) / (h * h);
}

// CÔNG THỨC BỔ SUNG TỪ WIKIPEDIA
// Lưu ý: "Three-point central difference" của Wikipedia trùng với
// centralDiff1 ở trên (Scheid), nên không lặp lại.

// (5) Three-point forward difference (Wikipedia)
// f'(x) ≈ [-f(x+2h) + 4f(x+h) - 3f(x)] / (2h)
// Độ chính xác O(h^2), tốt hơn forwardDiff (O(h)) nhưng tốn thêm 1 điểm
double threePointForward(FuncPtr f, double x, double h) {
    return (-f(x + 2 * h) + 4.0 * f(x + h) - 3.0 * f(x)) / (2.0 * h);
}

// (6) Three-point backward difference (Wikipedia)
// f'(x) ≈ [3f(x) - 4f(x-h) + f(x-2h)] / (2h)
double threePointBackward(FuncPtr f, double x, double h) {
    return (3.0 * f(x) - 4.0 * f(x - h) + f(x - 2 * h)) / (2.0 * h);
}

// (7) Five-point midpoint formula (Wikipedia)
// f'(x) ≈ [-f(x+2h) + 8f(x+h) - 8f(x-h) + f(x-2h)] / (12h)
// Độ chính xác O(h^4) - chính xác nhất trong các công thức trên
double fivePointMidpoint(FuncPtr f, double x, double h) {
    return (-f(x + 2 * h) + 8.0 * f(x + h) - 8.0 * f(x - h) + f(x - 2 * h)) / (12.0 * h);
}

// COMPLEX-STEP DERIVATIVE (Wikipedia)
// f'(x) ≈ Im[f(x + ih)] / h
// Đây KHÔNG dùng được với con trỏ hàm double(*)(double) vì f cần nhận
// đối số kiểu complex<double>. Nên ta định nghĩa con trỏ hàm riêng cho mục này.
typedef complex<double> (*ComplexFuncPtr)(complex<double>);

double complexStepDeriv(ComplexFuncPtr f, double x, double h) {
    complex<double> z(x, h); // x + i*h
    return imag(f(z)) / h;
}

// HÀM TEST
// Test với f(x) = x^3, có f'(x) = 3x^2, f''(x) = 6x (biết trước để so sánh)
double f_test(double x) {
    return x * x * x;
}

// Bản phức hoá của f_test để dùng cho complex-step
complex<double> f_test_complex(complex<double> z) {
    return z * z * z;
}

void printResult(const string& name, double approx, double exact) {
    cout << fixed << setprecision(10);
    cout << name << " = " << approx << "  | sai so tuyet doi = " << fabs(approx - exact) << "\n";
}

signed main() {
    double x = 2.0;     // điểm cần tính đạo hàm
    double h = 1e-4;    // bước nhảy

    double exact_f1 = 3.0 * x * x; // f'(2) = 3*(2^2) = 12
    double exact_f2 = 6.0 * x;     // f''(2) = 6*2   = 12

    cout << "Ham test: f(x) = x^3 tai x = " << x << ", h = " << h << "\n";
    cout << "f'(x) chinh xac  = " << exact_f1 << "\n";
    cout << "f''(x) chinh xac = " << exact_f2 << "\n\n";

    cout << "--- 4 cong thuc tu Scheid ---\n";
    printResult("Forward diff (f')", forwardDiff(f_test, x, h), exact_f1);
    printResult("Backward diff (f')", backwardDiff(f_test, x, h), exact_f1);
    printResult("Central diff bac 1 (f')", centralDiff1(f_test, x, h), exact_f1);
    printResult("Central diff bac 2 (f'')", centralDiff2(f_test, x, h), exact_f2);

    cout << "\n--- Cong thuc bo sung tu Wikipedia ---\n";
    printResult("3-point forward (f')", threePointForward(f_test, x, h), exact_f1);
    printResult("3-point backward (f')", threePointBackward(f_test, x, h), exact_f1);
    printResult("5-point midpoint (f')", fivePointMidpoint(f_test, x, h), exact_f1);

    cout << "\n--- Complex-step derivative (Wikipedia) ---\n";
    printResult("Complex-step (f')", complexStepDeriv(f_test_complex, x, h), exact_f1);

    return 0;
}