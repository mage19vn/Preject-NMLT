#ifndef PHANSO_H
#define PHANSO_H

#include<bits/stdc++.h>
using namespace std;

struct PhanSo {
    long long tu, mau;

    PhanSo();
    PhanSo(long long t, long long m);

    friend istream& operator>>(istream& in, PhanSo& ps);
    friend ostream& operator<<(ostream& out, const PhanSo& ps);

    PhanSo operator+(const PhanSo& ps) const;
    PhanSo operator-(const PhanSo& ps) const;
    PhanSo operator*(const PhanSo& ps) const;
    PhanSo operator/(const PhanSo& ps) const;
    PhanSo operator-() const;

    bool operator==(const PhanSo& ps) const;
};

PhanSo rutgon(const PhanSo& ps);
bool isZero(const PhanSo& ps);

#endif
