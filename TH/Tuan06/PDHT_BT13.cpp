#include <bits/stdc++.h>
#define int long long
using namespace std;

struct Func {
    double val; // gia tri f(x0)
    double der; // dao ham f'(x0)
};

class Differentiation_Operator {
public:
    static Func constant(double c) { // (a)
        // Dao ham cua mot hang so luon bang 0
        return {c, 0};
    }
    static Func identity(double x0) { // (b)
        // Dao ham cua x luon bang 1
        return {x0, 1};
    }
    static Func add(Func f, Func g) { // (c)
        // (f + g)' = f' + g'
        return {f.val + g.val, f.der + g.der};
    }
    static Func mul(Func f, Func g) { // (d)
        // (f*g)' = f'*g + f*g'
        return {f.val * g.val, f.der * g.val + f.val * g.der};
    }
    static Func scale(double c, Func f) { // (e)
        //Xem c nhu mot ham hang
        // Tinh dao ham cua (c * f) bang luat (d)
        return mul(constant(c), f);
    }
    static Func sub(Func f, Func g) { // (f)
        // f - g chinh la f + (-1)*g.
        // Dung luat (c) va luat (e)
        return add(f, scale(-1, g));
    }
    static Func reciprocal(Func g) { // (g)
        // 1 chia cho g(x0) (g.val phai khac 0)
        // Cong thuc dao ham -(g') / (g^2)
        return {1.0 / g.val, -g.der / (g.val * g.val)};
    }
    static Func div(Func f, Func g) { // (h)
        // f / g chinh là f * (1/g).
        // Lấy f nhan (d) voi nghich dao (g)
        return mul(f, reciprocal(g));
    }
    static Func compose(Func g_at_y0, Func f) { // Theorem 10.1.15
        // f tinh tai x0 (f.val va f.der)
        // g tinh tai y0 = f.val (truyen vao g_at_y0)
        // gia tri g
        // dao ham (g' * f')
        return {g_at_y0.val, g_at_y0.der * f.der};
    }
};

signed main() {
    double x0;
    cout << "Nhap x0: ";
    cin >> x0;
    // (g) va (h) yeu cau mau so khac 0 tai x0
    if (x0 == 0) cout << "Luu y: x0=0 khien reciprocal/quotient vo nghia (can g(x0) != 0).\n";

    Func c5 = Differentiation_Operator::constant(5); // ham hang f(x)=5
    Func id = Differentiation_Operator::identity(x0);// ham dong nhat f(x)=x, tai x0  

    Func sum  = Differentiation_Operator::add(id, c5); // x+5 tai x0
    Func prod = Differentiation_Operator::mul(id, id); // x*x tai x0
    Func scl  = Differentiation_Operator::scale(3, id); // 3x tai x0
    Func diff = Differentiation_Operator::sub(prod, id); // x^2-x tai x0
    Func recp = Differentiation_Operator::reciprocal(id); // 1/x tai x0
    Func quo  = Differentiation_Operator::div(sum, id); // (x+5)/x tai x0

    // chain rule: h(x) = (x+5)^2 = g(f(x)), f(x)=x+5, g(y)=y*y
    double y0    = sum.val;// y0 = f(x0)
    Func idY     = Differentiation_Operator::identity(y0);
    Func g_at_y0 = Differentiation_Operator::mul(idY, idY);// g(y0), g'(y0)
    Func comp    = Differentiation_Operator::compose(g_at_y0, sum);

    cout << fixed << setprecision(6);
    cout << "x+5: f=" << sum.val  << "  f'=" << sum.der  << "\n";
    cout << "x*x: f=" << prod.val << "  f'=" << prod.der << "\n";
    cout << "3x: f=" << scl.val  << "  f'=" << scl.der  << "\n";
    cout << "x^2-x: f=" << diff.val << "  f'=" << diff.der << "\n";
    cout << "1/x: f=" << recp.val << "  f'=" << recp.der << "\n";
    cout << "(x+5)/x: f=" << quo.val  << "  f'=" << quo.der  << "\n";
    cout << "(x+5)^2: f=" << comp.val << "  f'=" << comp.der << "\n";

    return 0;
}