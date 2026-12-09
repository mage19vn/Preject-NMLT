#include "MaTran.h"

MaTran::MaTran() {
    capMaTran = 1;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            a[i][j] = 0;
        }
    }
}

MaTran::MaTran(int cap) {
    if (cap < 1 || cap > 4)
        throw invalid_argument("Cap ma tran phai tu 1 den 4");
    capMaTran = cap;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            a[i][j] = 0;
        }
    }
}

istream& operator>>(istream& in, MaTran& mt) {
    do {
        cout << "Nhap cap ma tran (1-4): ";
        if (!(in >> mt.capMaTran)) return in;
        if (mt.capMaTran < 1 || mt.capMaTran > 4) cout << "Khong hop le! Vui long nhap lai: \n";
    } while (mt.capMaTran < 1 || mt.capMaTran > 4);
    cout << "Nhap ma tran: \n"; //nhập theo từng hàng
    for (int i = 0; i < mt.capMaTran; i++) {
        for (int j = 0; j < mt.capMaTran; j++) {
            if (!(in >> mt.a[i][j])) return in;
            if (!isfinite(mt.a[i][j])) {
                in.setstate(ios::failbit);
                return in;
            }
        }
    }

    return in;
}

ostream& operator<<(ostream& out, const MaTran& mt) {
    for (int i = 0; i < mt.capMaTran; i++) {
        for (int j = 0; j < mt.capMaTran; j++) {
            out << mt.a[i][j] << " ";
        }
        out << "\n";
    }

    return out;
}

MaTran MaTran::operator+(const MaTran& mt) {
    MaTran kq;

    if(capMaTran != mt.capMaTran){
        throw invalid_argument("Hai ma tran khong cung cap.");
    }

    kq.capMaTran = capMaTran;

    for (int i = 0; i < mt.capMaTran; i++) {
        for (int j = 0; j < mt.capMaTran; j++) {
            kq.a[i][j] = a[i][j] + mt.a[i][j];
        }
    }

    return kq;
}

MaTran MaTran::operator-(const MaTran& mt) {
    MaTran kq;

    if(capMaTran != mt.capMaTran) {
        throw invalid_argument("Hai ma tran khong cung cap.");
    }

    kq.capMaTran = capMaTran;

    for (int i = 0; i < mt.capMaTran; i++) {
        for (int j = 0; j < mt.capMaTran; j++) {
            kq.a[i][j] = a[i][j] - mt.a[i][j];
        }
    }

    return kq;
}

MaTran MaTran::operator*(const MaTran& mt) {
    MaTran kq;

    if(capMaTran != mt.capMaTran) {
        throw invalid_argument("Hai ma tran khong cung cap.");
    }

    kq.capMaTran = capMaTran;

    for (int i = 0; i < mt.capMaTran; i++) {
        for (int j = 0; j < mt.capMaTran; j++) {
            for (int m = 0; m < mt.capMaTran; m++) {
                kq.a[i][j] += a[i][m]*mt.a[m][j];
            }
        }
    }

    return kq;
}

double MaTran::DinhThuc() {
    double det = 0;

    if (capMaTran == 1) return det = a[0][0];

    for (int m = 0; m < capMaTran; m++) {
        MaTran con(capMaTran - 1);

        for (int i = 1; i < capMaTran; i++) {
            int cot = 0;

            for (int j = 0; j < capMaTran; j++) {
                if (j != m) {
                    con.a[i - 1][cot] = a[i][j];
                    cot++;
                }
            }
        }

        if (m % 2 == 0) {
            det += a[0][m] * con.DinhThuc();
        }
        else {
            det -= a[0][m] * con.DinhThuc();
        }
    }

    return det;
}

MaTran MaTran::NghichDao() {
    MaTran kq;

    double det = DinhThuc();

    if (fabs(det) < 1e-9) {
        throw runtime_error("Ma tran khong kha ngich");
    }

    kq.capMaTran = capMaTran;

    if (capMaTran == 1) {
        kq.a[0][0] = 1.0 / a[0][0];
        return kq;
    }

    for (int i = 0; i < capMaTran; i++) {
        for (int j = 0; j < capMaTran; j++) {
            MaTran con(capMaTran - 1);

            int hang = 0;

            for (int m = 0; m < capMaTran; m++) {
                if (m != i) {
                    int cot = 0;

                    for (int n = 0; n < capMaTran; n++) {
                        if (n != j) {
                            con.a[hang][cot] = a[m][n];
                            cot++;
                        }
                    }
                    hang++;
                }
            }

            double phuHop = con.DinhThuc();

            if ((i + j) % 2 != 0) phuHop = -phuHop;

            kq.a[j][i] = phuHop/det + 0.0;
        }
    }

    return kq;
}
