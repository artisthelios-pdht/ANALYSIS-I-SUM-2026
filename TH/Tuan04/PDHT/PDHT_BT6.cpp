#include <bits/stdc++.h>
#define int long long
using namespace std;
struct Interval{
    double a, b; // a: start, b: end
    bool a_close, b_close; //true neu '[' , ']'
    void print() const{
        cout << ( a_close ? '[':'(' ) << a << ',' << b << ( b_close ? ']':')' );
    }
};
bool sapxep(Interval& x, Interval& y){
    if (x.a != y.a) return x.a < y.a; //dua tren quy tac ham sort 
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
signed main() {
    vector<Interval>X;
    string tap_x;
    getline(cin, tap_x);
    istringstream tmp(tap_x); // doc input tu bien dong
    char L, R;
    double a, b;
    while (tmp >> L >> a >> b >> R) // doc lan luot ky tu
        X.push_back({a, b, L == '[', R == ']'});
    if (X.empty()){ 
        cout << "Khong co khoang nao.\n"; 
        return 0; 
    }

    cout << "\n";
    in("X (truoc gop) ", X);
    vector<Interval> Xgop = gopkhoang(X);
    in("X (sau gop) ", Xgop);
    vector<Interval> Xbar = Xgop;
    for (auto& k : Xbar) k.a_close = k.b_close = true;
    in("X_bar ", Xbar);
        set<double> hieu;
    for (const auto& k : Xgop) {
        if (!k.a_close) hieu.insert(k.a);
        if (!k.b_close) hieu.insert(k.b);
    }
    cout << "X_bar \\ X = { ";
    for (double p : hieu) cout << p << " ";
    cout << "}\n";
    return 0;
}
//input: [1 2] [2 3) (4 5] (6 7)
