
#ifndef SOPHUC_H
#define SOPHUC_H

#include <iostream>

struct SoPhuc {

union {
	struct {double thuc,ao;};	//dạng a+bi
	double v[2];			// v[0] = thực , v[1]=ảo
};
SoPhuc (double t=0, double a =0);

SoPhuc operator+(const SoPhuc& o) const;
SoPhuc operator-(const SoPhuc& o) const;
SoPhuc operator*(const SoPhuc& o) const;
SoPhuc operator/(const SoPhuc& o) const;
SoPhuc operator -()const;

bool operator== (const SoPhuc & o) const;
bool operator!= (const SoPhuc & o) const;
bool laZero () const;
};

std::istream& operator>>(std::istream& is, SoPhuc& z);
std::ostream& operator <<(std::ostream& os, const SoPhuc& z);

#endif
