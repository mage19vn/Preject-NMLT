#include "HonSo.h"
#include <cstdlib>
using namespace std;

HonSo::HonSo(long long n, long long t, long long m) : PhanSo(t, m) {
	phanNguyen = n;
	chuanHoa();
}

PhanSo HonSo::toPhanSo() const {
	if (phanNguyen == 0)
		return PhanSo(tu, mau);
	PhanSo wholePart(phanNguyen, 1), fractionalPart(tu, mau);
	if ((phanNguyen < 0) == (tu < 0))
		return wholePart + fractionalPart;
	return wholePart - fractionalPart;
}

void HonSo::gan(const PhanSo& p) {
	PhanSo normalized = rutgon(p);
	phanNguyen = normalized.tu / normalized.mau;
	tu = normalized.tu % normalized.mau;
	mau = normalized.mau;
	if (phanNguyen != 0 && tu < 0) tu = -tu;
	if (tu == 0) mau = 1;
}

HonSo HonSo::fromPhanSo(const PhanSo& p) {
	HonSo h;
	h.gan(p);
	return h;
}

void HonSo::chuanHoa() {
	gan(toPhanSo());
}

HonSo HonSo::operator+(const HonSo& o) const {
	return fromPhanSo(toPhanSo() + o.toPhanSo());
}
HonSo HonSo::operator-(const HonSo& o) const {
	return fromPhanSo(toPhanSo() - o.toPhanSo());
}
HonSo HonSo::operator*(const HonSo& o) const {
	return fromPhanSo(toPhanSo() * o.toPhanSo());
}
HonSo HonSo::operator/(const HonSo& o) const {
	return fromPhanSo(toPhanSo() / o.toPhanSo());
}
HonSo HonSo::operator-() const {
	return fromPhanSo(-toPhanSo());
}

bool HonSo::operator==(const HonSo& o) const {
	return toPhanSo() == o.toPhanSo();
}
bool HonSo::operator!=(const HonSo& o) const {
	return !(*this == o);
}
bool HonSo::laZero() const {
	return toPhanSo().tu == 0;
}

istream& operator>>(istream& is, HonSo& h) {
	long long n, t, m;
	if (!(is >> n >> t >> m)) return is;
	h = HonSo(n, t, m);
	return is;
}

ostream& operator<<(ostream& os, const HonSo& h) {
	if (h.tu == 0)              os << h.phanNguyen;
	else if (h.phanNguyen == 0) os << h.tu << "/" << h.mau;
	else                        os << h.phanNguyen << " " << h.tu << "/" << h.mau;
	return os;
}
