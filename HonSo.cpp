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
	long long dau = (phanNguyen < 0) ? -1 : 1;
	long long n = llabs(phanNguyen);
	long long t = llabs(tu);
	return PhanSo(dau * (n * mau + t), mau);
}

void HonSo::gan(const PhanSo& p) {
	phanNguyen = p.tu / p.mau;
	tu = p.tu % p.mau;
	mau = p.mau;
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
	is >> n >> t >> m;
	h = HonSo(n, t, m);
	return is;
}

ostream& operator<<(ostream& os, const HonSo& h) {
	if (h.tu == 0)              os << h.phanNguyen;
	else if (h.phanNguyen == 0) os << h.tu << "/" << h.mau;
	else                        os << h.phanNguyen << " " << h.tu << "/" << h.mau;
	return os;
}
