#include <bits/stdc++.h>
using namespace std;

typedef double (*FuncPtr)(double);

class PhepToanHamSo {
private:
    FuncPtr f;
    FuncPtr g;
public:
    PhepToanHamSo(FuncPtr f1, FuncPtr f2) {
        f = f1;
        g = f2;
    }
    double tong(double x){
        return f(x) + g(x);
    }
    double hieu(double x){
        return f(x) - g(x);
    }
    double tich(double x){
        return f(x) * g(x);
    }
    double thuong(double x) {
        if (g(x) == 0) {
            cout << "Loi: Mau so bang 0 tai x = " << x << "\n";
            return 0;
        }
        return f(x) / g(x);
    }
    double cucDai(double x){
        return max(f(x), g(x));
    }
    double cucTieu(double x){
        return min(f(x), g(x));
    }
    double nhanC(double c, double x){
        return c * f(x);
    }

};

double ham_f(double x){
    return x * x;
}
double ham_g(double x){
    return x + 2;
}

int main() {
    PhepToanHamSo Func(ham_f, ham_g);
    double x = 3.0;
    cout << "f + g= " << Func.tong(x) << '\n';
    cout << "f - g= " << Func.hieu(x) << '\n';
    cout << "f * g= " << Func.tich(x) << '\n';
    cout << "f / g= " << Func.thuong(x) << '\n';
    cout << "max(f,g)  = " << Func.cucDai(x) << '\n';
    cout << "min(f,g)  = " << Func.cucTieu(x) << '\n';
    cout << "Nhan hang so(10*f) = " << Func.nhanC(10, x) << '\n';
    return 0;
}