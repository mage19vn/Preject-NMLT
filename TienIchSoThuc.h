#ifndef TIENICHSOTHUC_H
#define TIENICHSOTHUC_H

#include <cmath>
#include <string>
#include <sstream>

const double EPSILON = 1e-9;
//EPSILON là giới hạn của số

//x có bằng (0) không (double không so sánh ==0 được vì có sai số)
inline bool laBang0 (double x) {
return std::fabs(x)<EPSILON;
}

// xem a và b có bằng nhau không ?
inline bool bangNhau (double a, double b){
return laBang0(a-b);
}

//hàm đổi double sang chuỗi đẹp
inline std::string soThucToString (double x){
if (laBang0(x)) x=0;
std::ostringstream os;
os << x;
return os.str();
}

#endif
