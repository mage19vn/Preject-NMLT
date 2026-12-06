
#ifndef HONSO_H
#define HONSO_H

#include <iostream>
#include "PhanSo.h"


struct HonSo: public PhanSo{
long long phanNguyen;

HonSo(long long n=0, long long t = 0, long long m = 1) ;

PhanSo toPhanSo() const;
static HonSo fromPhanSo(const PhanSo& p);
void gan(const PhanSo& p);
void chuanHoa();

HonSo operator+(const HonSo& o) const;
HonSo operator-(const HonSo& o) const;
HonSo operator*(const HonSo& o) const;
HonSo operator/(const HonSo& o) const;
HonSo operator -() const;

bool operator ==(const HonSo& o) const;
bool operator !=(const HonSo& o) const;
bool laZero() const;
};
istream& operator>> (istream& is, HonSo& h);
ostream& operator <<(ostream& os, const HonSo& h);

#endif
