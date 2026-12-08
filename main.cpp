#include<iostream>
#include<limits>
#include "Solver.h"
#include "PhanSo.h"
using namespace std;

template <typename T>
void giaiPhuongTrinh(int dang) {
    T a, b;

    cout << "Nhap a: ";
    cin >> a;
    cout << "Nhap b: ";
    cin >> b;

    if (!cin) {
        cout << "Du lieu khong hop le.\n";
        return;
    }

    PhuongTrinh<T> p;
    p.a = a;
    p.b = b;

    if (dang == 2) {
        T c, d;

        cout << "Nhap c: ";
        cin >> c;
        cout << "Nhap d: ";
        cin >> d;

        if (!cin) {
            cout << "Du lieu khong hop le.\n";
            return;
        }

        if constexpr (is_same_v<T, MaTran>) {
            if (a.capMaTran != b.capMaTran || a.capMaTran != c.capMaTran ||
                a.capMaTran != d.capMaTran) {
                cout << "Cac ma tran phai cung cap.\n";
                return;
            }
        }

        p.a = a - c;
        p.b = b - d;
    }

    p.solve();

    if (p.type == 0) cout << "Phuong trinh co vo so nghiem.\n";
    else if (p.type == 1) cout << "Phuong trinh vo nghiem.\n";
    else if (p.type == 2) {
        cout << "Phuong trinh co nghiem duy nhat:\nx = " << p.x1 << '\n';
    }
}

int main() {
    // freopen("test.inp", "r", stdin);
    // freopen("test.out", "w", stdout);

    while (true) {
        if (cin.eof()) break;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "\nGIAI PHUONG TRINH BAC NHAT\n";
        cout << "1. So nguyen\n";
        cout << "2. So thuc\n";
        cout << "3. Phan so\n";
        cout << "4. Ma tran\n";
        cout << "0. Thoat\n";
        cout << "Chon dang so: ";

        int chon;
        if (!(cin >> chon)) {
            if (cin.eof()) break;
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        if (chon == 0) break;
        if (chon < 1 || chon > 4) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        cout << "1. a * x + b = 0\n";
        cout << "2. a * x + b = c * x + d\n";
        cout << "Chon dang phuong trinh: ";

        int dang;
        if (!(cin >> dang) || (dang != 1 && dang != 2)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (chon) {
            case 1:
                giaiPhuongTrinh<int>(dang);
                break;
            case 2:
                giaiPhuongTrinh<double>(dang);
                break;
            case 3:
                cout << "Moi phan so nhap tu so va mau so (khac 0).\n";
                giaiPhuongTrinh<PhanSo>(dang);
                break;
            case 4:
                cout << "Nhap cac ma tran cung cap (1-4), cac phan tu theo tung hang.\n";
                try {
                    giaiPhuongTrinh<MaTran>(dang);
                }
                catch (const invalid_argument& e) {
                    cout << e.what() << '\n';
                }
                break;
        }
    }
    return 0;
}
