#include <iostream>
using namespace std;
typedef double (*FuncPtr)(double);

void check_I1(FuncPtr f, FuncPtr g, FuncPtr h, double x) {
        // 1. (f + g) o h = (f o h) + (g o h)
    // LHS: (f + g)(h(x)) = f(h(x)) + g(h(x))
    double lhs = f(h(x)) + g(h(x));
    // RHS: f(h(x)) + g(h(x))
    double rhs = f(h(x)) + g(h(x)); 
    cout << "1. (f + g) o h = (f o h) + (g o h)\n";
    cout << "   LHS = " << lhs << " | RHS = " << rhs << " => " << (lhs == rhs ? "DUNG" : "SAI") << "\n\n";
}

void check_I2(FuncPtr f, FuncPtr g, FuncPtr h, double x) {
    // 2. f o (g + h) = (f o g) + (f o h)
    // LHS: f(g(x) + h(x))
    double lhs = f(g(x) + h(x));
    // RHS: f(g(x)) + f(h(x))
    double rhs = f(g(x)) + f(h(x));
    cout << "2. f o (g + h) = (f o g) + (f o h)\n";
    cout << "   LHS = " << lhs << " | RHS = " << rhs << " => " << (lhs == rhs ? "DUNG" : "SAI") << "\n";
}

void check_I3(FuncPtr f, FuncPtr g, FuncPtr h, double x) {
    // 3. (f + g) * h = (f * h) + (g * h)
    // LHS: (f(x) + g(x)) * h(x)
    double lhs = (f(x) + g(x)) * h(x);
    // RHS: (f(x) * h(x)) + (g(x) * h(x))
    double rhs = (f(x) * h(x)) + (g(x) * h(x));
    cout << "3. (f + g) * h = (f * h) + (g * h)\n";
    cout << "   LHS = " << lhs << " | RHS = " << rhs << " => " << (lhs == rhs ? "DUNG" : "SAI") << "\n\n";
}

void check_I4(FuncPtr f, FuncPtr g, FuncPtr h, double x) {
    // 4. f * (g + h) = (f * g) + (f * h)
    // LHS: f(x) * (g(x) + h(x))
    double lhs = f(x) * (g(x) + h(x));
    // RHS: (f(x) * g(x)) + (f(x) * h(x))
    double rhs = (f(x) * g(x)) + (f(x) * h(x));
    cout << "4. f * (g + h) = (f * g) + (f * h)\n";
    cout << "   LHS = " << lhs << " | RHS = " << rhs << " => " << (lhs == rhs ? "DUNG" : "SAI") << "\n";
}

// Chọn f(x) = x^2 để dễ dàng bẻ gãy đẳng thức số 2
double f(double x) { return x * x; } 
double g(double x) { return x + 2; }
double h(double x) { return 3 * x; }

int main() {
    double x = 2.0; // gia tri x bat ki
    cout << "Voi f(x) = x^2, g(x) = x + 2, h(x) = 3x\n\n";
    check_I1(f, g, h, x);
    check_I2(f, g, h, x);
    check_I3(f, g, h, x);
    check_I4(f, g, h, x);
    return 0;
}