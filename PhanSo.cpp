#include "PhanSo.h"

namespace {
const long long MIN_VALUE = numeric_limits<long long>::min();
const long long MAX_VALUE = numeric_limits<long long>::max();

void throwOverflow() {
    throw overflow_error("Tran so: phan so vuot gioi han long long");
}

unsigned long long magnitude(long long x) {
    return x < 0 ? 0ULL - static_cast<unsigned long long>(x)
                 : static_cast<unsigned long long>(x);
}

long long divideByGcd(long long x, unsigned long long commonDivisor) {
    if (commonDivisor > static_cast<unsigned long long>(MAX_VALUE))
        return x == MIN_VALUE ? -1 : 0;
    return x / static_cast<long long>(commonDivisor);
}

long long checkedAdd(long long a, long long b) {
    if ((b > 0 && a > MAX_VALUE - b) || (b < 0 && a < MIN_VALUE - b)) throwOverflow();
    return a + b;
}

long long checkedSubtract(long long a, long long b) {
    if ((b > 0 && a < MIN_VALUE + b) || (b < 0 && a > MAX_VALUE + b)) throwOverflow();
    return a - b;
}

long long checkedMultiply(long long a, long long b) {
    if (a > 0) {
        if ((b > 0 && a > MAX_VALUE / b) || (b < 0 && b < MIN_VALUE / a)) throwOverflow();
    }
    else if (a < 0) {
        if ((b > 0 && a < MIN_VALUE / b) || (b < 0 && a < MAX_VALUE / b)) throwOverflow();
    }
    return a * b;
}

PhanSo makeFraction(long long numerator, long long denominator) {
    if (denominator == 0) throw invalid_argument("Mau so phai khac 0");
    auto commonDivisor = gcd(magnitude(numerator), magnitude(denominator));
    numerator = divideByGcd(numerator, commonDivisor);
    denominator = divideByGcd(denominator, commonDivisor);
    if (denominator < 0) {
        numerator = checkedSubtract(0, numerator);
        denominator = checkedSubtract(0, denominator);
    }
    PhanSo result;
    result.tu = numerator;
    result.mau = denominator;
    return result;
}
}

PhanSo::PhanSo() {
    tu = 0;
    mau = 1;
}

PhanSo::PhanSo(long long t, long long m) {
    *this = makeFraction(t, m);
}

istream& operator>>(istream& in, PhanSo& ps) {
    if (!(in >> ps.tu)) return in;
    do {
        if (!(in >> ps.mau)) return in;
        if (ps.mau == 0) cout << "Wrong PS\n";
    } while (ps.mau == 0);

    ps = rutgon(ps);
    return in;
}

ostream& operator<<(ostream& out, const PhanSo& ps) {
    out << ps.tu << "/" << ps.mau;
    return out;
}

PhanSo PhanSo::operator+(const PhanSo& ps) const {
    PhanSo kq;

    long long commonDivisor = gcd(mau, ps.mau);
    long long leftNumerator = checkedMultiply(tu, ps.mau / commonDivisor);
    long long rightNumerator = checkedMultiply(ps.tu, mau / commonDivisor);
    long long numerator = checkedAdd(leftNumerator, rightNumerator);
    long long reductionFactor = static_cast<long long>(gcd(magnitude(numerator), magnitude(commonDivisor)));
    kq.tu = numerator / reductionFactor;
    kq.mau = checkedMultiply(mau / commonDivisor, ps.mau / reductionFactor);

    return rutgon(kq);
}

PhanSo PhanSo::operator-(const PhanSo& ps) const {
    if (ps.tu == MIN_VALUE) {
        long long commonDivisor = gcd(mau, ps.mau);
        long long leftNumerator = checkedMultiply(tu, ps.mau / commonDivisor);
        long long rightNumerator = checkedMultiply(ps.tu, mau / commonDivisor);
        long long numerator = checkedSubtract(leftNumerator, rightNumerator);
        long long reductionFactor = static_cast<long long>(gcd(magnitude(numerator), magnitude(commonDivisor)));
        long long denominator = checkedMultiply(mau / commonDivisor, ps.mau / reductionFactor);
        return makeFraction(numerator / reductionFactor, denominator);
    }
    PhanSo temp(-ps.tu, ps.mau);
    return *this+temp;
}

PhanSo PhanSo::operator*(const PhanSo& ps) const {
    PhanSo kq;

    auto firstDivisor = gcd(magnitude(tu), magnitude(ps.mau));
    auto secondDivisor = gcd(magnitude(ps.tu), magnitude(mau));
    kq.tu = checkedMultiply(divideByGcd(tu, firstDivisor), divideByGcd(ps.tu, secondDivisor));
    kq.mau = checkedMultiply(divideByGcd(mau, secondDivisor), divideByGcd(ps.mau, firstDivisor));

    return rutgon(kq);
}

PhanSo PhanSo::operator/(const PhanSo& ps) const {
    if (ps.tu == 0) throw runtime_error("Not ZERO div");
    if (ps.tu == MIN_VALUE) {
        auto firstDivisor = gcd(magnitude(tu), magnitude(ps.tu));
        auto secondDivisor = gcd(magnitude(mau), magnitude(ps.mau));
        long long numerator = checkedMultiply(divideByGcd(tu, firstDivisor), divideByGcd(ps.mau, secondDivisor));
        long long denominator = checkedMultiply(divideByGcd(mau, secondDivisor), divideByGcd(ps.tu, firstDivisor));
        return makeFraction(numerator, denominator);
    }
    PhanSo temp(ps.mau, ps.tu);
    return *this * temp;
}

PhanSo PhanSo::operator-() const {
    return makeFraction(checkedSubtract(0, tu), mau);
}

bool PhanSo::operator==(const PhanSo& ps) const {
    PhanSo a = rutgon(*this), b = rutgon(ps);
    return a.tu == b.tu && a.mau == b.mau;
}

PhanSo rutgon(const PhanSo& ps) {
    return makeFraction(ps.tu, ps.mau);
}

bool isZero(const PhanSo& ps) {
    return ps.tu == 0;
}
