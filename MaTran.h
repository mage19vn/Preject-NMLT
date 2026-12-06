#ifndef MATRAN_H
#define MATRAN_H

#include <iostream>
#include<bits/stdc++.h>
using namespace std;

struct MaTran {
    int capMaTran;
    double a[4][4];

    MaTran();
    MaTran(int cap);

    friend istream& operator>>(istream& in, MaTran& mt);
    friend ostream& operator<<(ostream& out, const MaTran& mt);

    MaTran operator+(const MaTran& mt);
    MaTran operator-(const MaTran& mt);
    MaTran operator*(const MaTran& mt);

    double DinhThuc();
    MaTran NghichDao();
};

#endif
