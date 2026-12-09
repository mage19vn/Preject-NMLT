#include "SoPhuc.h"
#include "TienIchSoThuc.h"
#include <stdexcept>
#include <string>
#include <cmath>
using namespace std;
 
SoPhuc::SoPhuc(double t, double a) {
	thuc = t;
	ao = a;
}
SoPhuc  SoPhuc:: operator +(const SoPhuc& o) const {
	return SoPhuc(thuc + o.thuc, ao + o.ao);
}
SoPhuc  SoPhuc:: operator -(const SoPhuc& o) const {
	return SoPhuc(thuc - o.thuc, ao - o.ao);
}
SoPhuc  SoPhuc:: operator *(const SoPhuc& o) const {
	return SoPhuc(thuc * o.thuc - ao * o.ao,thuc* o.ao +ao*o.thuc);
}
SoPhuc  SoPhuc:: operator /(const SoPhuc& o) const {
	double mau = o.thuc * o.thuc + o.ao * o.ao;
	if (o.laZero())
		throw runtime_error("Loi: chia cho so phuc 0 + 0i");
	return SoPhuc((thuc * o.thuc + ao * o.ao) / mau, (ao * o.thuc - thuc * o.ao) / mau);
}
SoPhuc SoPhuc:: operator- ()const {
	return SoPhuc(-thuc, -ao);
}
bool SoPhuc ::operator==(const SoPhuc& o) const {
	return bangNhau(thuc, o.thuc) && bangNhau(ao, o.ao);
}
bool SoPhuc:: operator != (const SoPhuc& o)const {
	return !(*this == o);
}
bool SoPhuc::laZero() const {
	return laBang0(thuc) && laBang0(ao);
}
istream& operator >>(istream& is, SoPhuc& z) {
	is >> z.thuc >> z.ao;
	if (is && (!isfinite(z.thuc) || !isfinite(z.ao))) is.setstate(ios::failbit);
	return is;
}
ostream& operator <<(ostream& os, const SoPhuc& z) {
	bool thucZero = laBang0(z.thuc);
	bool aoZero = laBang0(z.ao);

if (aoZero) {
	os << soThucToString(z.thuc);
	return os;
}
double giaTri = fabs(z.ao);
string phanAo;
if (bangNhau(giaTri, 1)) phanAo = "i";
else phanAo = soThucToString(giaTri) + "i";

if (thucZero) {
	if (z.ao < 0) os << "-";
	os << phanAo;
	return os;
}

os << soThucToString(z.thuc)
<< (z.ao < 0 ? " - " : " + ")
	<< phanAo;
return os;
}
