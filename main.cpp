#include<iostream>
#include<limits>
#include<fstream>
#include<sstream>
#include "Solver.h"
#include "PhanSo.h"
#include "HonSo.h"

#include "SoPhuc.h"
using namespace std;

template <typename T>
bool readCoefficient(T& x) {
    if constexpr (is_arithmetic_v<T>) {
        string token;
        if (!(cin >> token)) return false;
        istringstream input(token);
        if (!(input >> x) || input.peek() != char_traits<char>::eof() ||
            !isfinite(static_cast<double>(x))) {
            cin.setstate(ios::failbit);
            return false;
        }
    }
    else if (!(cin >> x)) return false;
    return true;
}

template <typename T>
void giaiPhuongTrinh(int dang) {
    T a, b;

    cout << "Nhap a: ";
    if (!readCoefficient(a)) {
        cout << "Du lieu khong hop le.\n";
        return;
    }
    cout << "Nhap b: ";
    if (!readCoefficient(b)) {
        cout << "Du lieu khong hop le.\n";
        return;
    }

    if (!cin) {
        cout << "Du lieu khong hop le.\n";
        return;
    }

    using Coefficient = conditional_t<is_same_v<T, int>, long long, T>;
    PhuongTrinh<Coefficient> p;
    p.a = a;
    p.b = b;

    if (dang == 2) {
        T c, d;

        cout << "Nhap c: ";
        if (!readCoefficient(c)) {
            cout << "Du lieu khong hop le.\n";
            return;
        }
        cout << "Nhap d: ";
        if (!readCoefficient(d)) {
            cout << "Du lieu khong hop le.\n";
            return;
        }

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

        p.a = static_cast<Coefficient>(a) - static_cast<Coefficient>(c);
        p.b = static_cast<Coefficient>(b) - static_cast<Coefficient>(d);
    }

    p.solve();

    ostringstream resultText;
    if (p.type == 0) resultText << "Phuong trinh co vo so nghiem.\n";
    else if (p.type == 1) resultText << "Phuong trinh vo nghiem.\n";
    else if (p.type == 2) {
        resultText << "Phuong trinh co nghiem duy nhat:\nx = " << p.x1 << '\n';
    }
    else resultText << "Ma tran he so suy bien.\n";
    cout << resultText.str();
    ofstream historyFile("equation_history.txt", ios::app);
    if (historyFile) {
        historyFile << "Dang " << dang << ": a = " << a << "; b = " << b;
        if (dang == 2) historyFile << "; a-c = " << p.a << "; b-d = " << p.b;
        historyFile << '\n' << resultText.str() << '\n';
    }
    else cout << "Khong ghi duoc lich su.\n";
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
        cout << "5. Hon so\n";
        cout << "6. So phuc\n";
        cout << "0. Thoat\n";
        cout << "Chon dang so: ";

        int chon;
        if (!readCoefficient(chon)) {
            if (cin.eof()) break;
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        if (chon == 0) break;
        if (chon < 1 || chon > 6) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        cout << "1. a * x + b = 0\n";
        cout << "2. a * x + b = c * x + d\n";
        cout << "Chon dang phuong trinh: ";

        int dang;
        if (!readCoefficient(dang) || (dang != 1 && dang != 2)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        try {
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
                giaiPhuongTrinh<MaTran>(dang);
                break;
            case 5:
                cout << "Moi hon so nhap phan nguyen, tu so va mau so.\n";
                giaiPhuongTrinh<HonSo>(dang);
                break;
            case 6:
                cout << "Moi so phuc nhap phan thuc va phan ao.\n";
                giaiPhuongTrinh<SoPhuc>(dang);
                break;
          }
        }
        catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
    return 0;
}
