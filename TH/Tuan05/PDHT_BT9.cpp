#include <bits/stdc++.h>
#define int long long
using namespace std;
// Hợp của một số hữu hạn các tập đóng cũng là một tập đóng
// Nhập danh sách đoạn => gộp đoạn như ở BT6
struct Interval{
    double a, b; // a: start, b: end
    bool a_close, b_close; //true neu '[' , ']'
    void print() const { 
        cout << (a_close ? '[' : '(');
            // In giá trị a
            if (a == -INFINITY) cout << "-inf";
            else cout << a;
            cout << " ";

            // In giá trị b
            if (b == INFINITY) cout << "+inf";
            else cout << b;
            // In ngoặc phải
        cout << (b_close ? ']' : ')');
    }
};
// Hàm xử lý chuỗi nhập vào để nhận diện vô cực
double parseNum(string s) {
    if (s == "-inf" || s == "-INF") return -INFINITY;
    if (s == "inf" || s == "+inf" || s == "INF") return INFINITY;
    return stod(s); // Ép chuỗi thành số thực hữu hạn
}
bool sapxep(const Interval& x, const Interval& y){
    if (x.a != y.a) return x.a < y.a; //dua tren quy tac ham sort 
    if (x.a == -INFINITY) return false; //eg 2 cái - vô cùng kh cần so sánh 
    return x.a_close > y.a_close;
}
vector<Interval>gopkhoang(vector<Interval>ds){
    if(ds.empty()) return {};
    sort(ds.begin(),ds.end(),sapxep);//sap xep danh sach
    vector<Interval>kq;
    Interval cur = ds[0];
    for(int i = 1; i < (int)ds.size(); i++){
        Interval next = ds[i];
        bool chong = cur.b > next.a;
        bool ke = (cur.b == next.a) && (cur.b_close || next.a_close);
        if(chong || ke){
            if(next.b > cur.b){
                cur.b = next.b;
                cur.b_close = next.b_close;
            }
            else if(next.b == cur.b) cur.b_close = cur.b_close || next.b_close; 
        }else{
                kq.push_back(cur);
                cur = next;
        }
    }
    kq.push_back(cur);
    return kq;
}
void in(const string& ten, const vector<Interval>& ds){
    cout << ten << " = ";
    for(int i = 0; i < (int)ds.size(); i++){
        ds[i].print();
        if(i+1 < (int)ds.size()) cout << " U ";
    }
    cout << '\n';
}
//BT 9.
bool kiemTraTapDong(const vector<Interval>& ds) {
    // Tập rỗng theo định nghĩa topology vừa đóng vừa mở
    if (ds.empty()) return true; 
    for (const auto& k : ds) {
        // Mút trái: Nếu là ngoặc tròn BẮT BUỘC giá trị phải là âm vô cực
        if (!k.a_close && k.a != -INFINITY) {
            return false;
        }
        // Mút phải: Nếu là ngoặc tròn BẮT BUỘC giá trị phải là dương vô cực
        if (!k.b_close && k.b != INFINITY) {
            return false;
        }
    }
    return true;
}
signed main() {
    vector<Interval> X;
    string tap_x;
    cout << "Nhap cac tap hop: ";
    getline(cin, tap_x);
    istringstream tmp(tap_x);
    char L, R;
    string sa, sb;
    
    // Đọc từng khoảng, ví dụ: [ 1 2 ] hoặc ( -inf 5 ]
    while (tmp >> L >> sa >> sb >> R) {
        double a = parseNum(sa);
        double b = parseNum(sb);
        X.push_back({a, b, L == '[', R == ']'});
    }
    if (X.empty()) { 
        cout << "Khong co khoang nao.\n"; 
        return 0; 
    }

    vector<Interval> Xgop = gopkhoang(X);
    // Implement Ex 9.1.7: Kiểm tra tính đóng
    if (kiemTraTapDong(Xgop)) {
        cout << "X LA TAP DONG (Closed Set).\n";
    } else {
        cout << "X KHONG PHAI la tap dong.\n";
    }
    return 0;
}