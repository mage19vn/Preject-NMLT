#ifndef PHANSO_H
#define PHANSO_H

#include<iostream>
#include<bits/stdc++.h>
using namespace std;

struct PhanSo {
    long long tu, mau;

    PhanSo();
    PhanSo(long long t, long long m);

    friend istream& operator>>(istream& in, PhanSo& ps);
    friend ostream& operator<<(ostream& out, const PhanSo& ps);

    PhanSo operator+(const PhanSo& ps);
    PhanSo operator-(const PhanSo& ps);
    PhanSo operator*(const PhanSo& ps);
    PhanSo operator/(const PhanSo& ps);

};

PhanSo rutgon(const PhanSo& ps);

HonSo p2h(const PhanSo& ps);
PhanSo h2p(const HonSo& hs);

#endif
