#include<iostream>
#include "PhanSo.h"
using namespace std;

int main() {
    freopen("test.inp", "r", stdin);
    freopen("test.out", "w", stdout);
    PhanSo a, b;
    cin >> a >> b;
    cout << a * b;
    return 0;
}