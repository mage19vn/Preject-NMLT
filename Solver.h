
#ifndef SOLVER_H
#define SOLVER_H

#include <iostream>
#include <cmath>
#include <type_traits>
#include <stdexcept>
#include "MaTran.h"
#include "PhanSo.h"

using namespace std;

template <typename T>
bool isZ(const T& x) {
    if constexpr (is_integral_v<T>)
        return x == 0;

    else if constexpr (is_floating_point_v<T>)
        return abs(x) < 1e-9;

    else if constexpr (is_same_v<T, PhanSo>)
        return isZero(x);
    else
        return x.laZero();
}

template <typename T>
struct PhuongTrinh {
    T a, b;

    unsigned int type : 2;

    using Result = conditional_t<is_integral_v<T>, double, T>;

    Result x1, x2;

    PhuongTrinh(T x = T{}, T y = T{})
        : a(x), b(y), type(3), x1{}, x2{} {}

    void solve() {
        type = 3;
        x1 = Result{};
        x2 = Result{};
        if constexpr (is_floating_point_v<T>) {
            if (!isfinite(a) || !isfinite(b))
                throw overflow_error("Tran so: he so khong huu han");
        }
        if (isZ(a)) {
            if (isZ(b))
                type = 0;
            else
                type = 1;
        }
        else {
            if constexpr (is_integral_v<T>)
                x1 = -static_cast<double>(b) / a;
            else
                x1 = (T{} - b) / a;

            if constexpr (is_arithmetic_v<Result>) {
                if (!isfinite(x1))
                    throw overflow_error("Tran so: nghiem khong huu han");
                if (x1 == 0) x1 = 0;
            }
            type = 2;
        }
    }
};

// Phuong trinh ma tran: a * x + b = 0.
template <>
struct PhuongTrinh<MaTran> {
    MaTran a, b;

    unsigned int type : 2;

    using Result = MaTran;

    Result x1, x2;

    PhuongTrinh(MaTran x = MaTran{}, MaTran y = MaTran{})
        : a(x), b(y), type(3), x1{}, x2{} {}

    void solve() {
        type = 3;
        x1 = MaTran{};
        x2 = MaTran{};

        int n = a.capMaTran;
        if (n < 1 || n > 4 || b.capMaTran != n)
            throw invalid_argument("Hai ma tran phai cung cap tu 1 den 4");

        x1 = MaTran(n);
        x2 = MaTran(n);

        double mt[4][8] = {};
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                mt[i][j] = a.a[i][j];
                mt[i][n + j] = -b.a[i][j];
            }
        }

        int hang = 0;
        int cotTru[4] = {};
        for (int cot = 0; cot < n && hang < n; cot++) {
            int chon = hang;
            for (int i = hang + 1; i < n; i++) {
                if (abs(mt[i][cot]) > abs(mt[chon][cot]))
                    chon = i;
            }

            if (isZ(mt[chon][cot])) continue;

            for (int j = 0; j < 2 * n; j++)
                swap(mt[hang][j], mt[chon][j]);

            double tru = mt[hang][cot];
            for (int j = cot; j < 2 * n; j++)
                mt[hang][j] /= tru;

            for (int i = 0; i < n; i++) {
                if (i == hang) continue;

                double heSo = mt[i][cot];
                for (int j = cot; j < 2 * n; j++)
                    mt[i][j] -= heSo * mt[hang][j];
            }

            cotTru[hang] = cot;
            hang++;
        }
        if (hang > 0 && hang < n) return;

        for (int i = hang; i < n; i++) {
            for (int j = n; j < 2 * n; j++) {
                if (!isZ(mt[i][j])) {
                    type = 1;
                    return;
                }
            }
        }

        
        for (int i = 0; i < hang; i++) {
            for (int j = 0; j < n; j++)
                x1.a[cotTru[i]][j] = mt[i][n + j] + 0.0;
        }

        type = (hang == n) ? 2 : 0;
    }
};

#endif
