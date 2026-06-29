#include <bits/stdc++.h>
#define int long long
using namespace std;

struct Interval {
    double a, b;
    bool a_close, b_close;
    void print() const {
        cout << (a_close ? '[' : '(') << a << ", " << b << (b_close ? ']' : ')');
    }
};

signed main() {
    vector<Interval> X;
    string tap_x;
    getline(cin, tap_x);
    istringstream tmp(tap_x);
    char L, R;
    double a, b, M = 0;
    
    while (tmp >> L >> a >> b >> R) {
        X.push_back({a, b, L == '[', R == ']'});
    }
    
    if (X.empty()) { 
        cout << "Khong co khoang nao.\n"; 
        return 0; 
    }

    for (int i = 0; i < X.size(); i++) {
    // Tìm max trị tuyệt đối của mút a và b trong khoảng hiện tại
    double current_max = max(abs(X[i].a), abs(X[i].b));
    
    // Cập nhật M nếu tìm thấy giá trị lớn hơn
    if (current_max > M) {
        M = current_max;
    }
}

    // In kết quả
    cout << "Tap X = ";
    for (size_t i = 0; i < X.size(); i++) {
        X[i].print();
        if (i + 1 < X.size()) cout << " U ";
    }
    cout << '\n';
    cout << "M min de X thuoc [-M, M] la: M = " << M << '\n';
    return 0;
}
// Nếu chỉ nhập 2 số e.g., [a, b], (a, b), [a, b), (a, b] thì chỉ cần
// tìm max của 2 số a, b thì sẽ tìm dc min của M = max(abs(a), abs(b));