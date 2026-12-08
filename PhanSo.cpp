#include "PhanSo.h"

PhanSo::PhanSo() {
    tu = 0;
    mau = 1;
}

PhanSo::PhanSo(long long t, long long m) {
    tu = t;
    mau = m;
}

istream& operator>>(istream& in, PhanSo& ps) {
    in >> ps.tu;
    do {
        in >> ps.mau;
        if (ps.mau == 0) cout << "Wrong PS";
    } while (ps.mau == 0);

    return in;
}

ostream& operator<<(ostream& out, const PhanSo& ps) {
    out << ps.tu << "/" << ps.mau;
    return out;
}

PhanSo PhanSo::operator+(const PhanSo& ps) {
    PhanSo kq;
    
    kq.tu = tu*ps.mau + ps.tu*mau;
    kq.mau = mau*ps.mau;

    return rutgon(kq);
}

PhanSo PhanSo::operator-(const PhanSo& ps) {
    PhanSo temp(-ps.tu, ps.mau);
    return *this+temp;
}

PhanSo PhanSo::operator*(const PhanSo& ps) {
    PhanSo kq;
    
    kq.tu = tu*ps.tu;
    kq.mau = mau*ps.mau;

    return rutgon(kq);
}

PhanSo PhanSo::operator/(const PhanSo& ps) {
    if (ps.tu == 0) throw runtime_error("Not ZERO div");
    PhanSo temp(ps.mau, ps.tu);
    return *this * temp;
}

bool PhanSo::operator==(const PhanSo& ps) const {
    return tu * ps.mau == ps.tu * mau;
}

PhanSo rutgon(const PhanSo& ps) {
    long long t = ps.tu;
    long long m = ps.mau;

    if (m < 0) {
        t = -t;
        m = -m;
    }

    long long gcd = __gcd(t, m);

    return PhanSo(t/gcd, m/gcd);
}

bool isZero(const PhanSo& ps) {
    return ps.tu == 0;
}