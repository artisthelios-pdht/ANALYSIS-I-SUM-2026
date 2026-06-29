#include <bits/stdc++.h>
using namespace std;

/*
    Thỏa mãn: |a_j - a_k| <= epsilon với mọi j, k >= N.
*/
bool isEpsilonSteady(vector<double>seq, int start_idx, double epsilon) {
    if (start_idx >= seq.size()) return true;
    for(int i = start_idx; i < seq.size(); ++i){
        for(int j = start_idx; j < seq.size(); ++j){
            if(abs(seq[i] - seq[j]) > epsilon) return false;
        }
    }
    return true;
}

/*
    Tìm chỉ số N 
*/
int findEventualSteady(vector<double>seq, double epsilon) {
    for (int i = 0; i < seq.size(); ++i) {
        if (isEpsilonSteady(seq, i, epsilon)) {
            return i;
        }
    }
    return -1;
}

int main() {
    vector<double> seq = {1.5, 1.2, 1.05, 1.01, 1.005, 1.001};
    double epsilon = 0.1;
    int n_idx = findEventualSteady(seq, epsilon);

    if (n_idx != -1) {
        cout << "Day eventually " << epsilon << "-steady tai index N = " << n_idx << endl;
        cout << "Cac phan tu thoa man dieu kien: ";
        for (int i = n_idx; i < seq.size(); ++i) {
            cout << seq[i] << " ";
        }
        cout << endl;
    } else {
        cout << "Khong tim thay chi so N thoa man trong day nay." << endl;
    }

    return 0;
}