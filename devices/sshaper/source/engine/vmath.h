// Sshaper: the same maths on many tones at once (CPU, the 25a optimisation run). Plain loops over arrays that never
// overlap, no branches or library calls inside, so the compiler works 4 or 8 of them a step (AVX on Intel, NEON on Apple
// Silicon). Each polynomial is the Taylor series of 2^f, f in -0.5 .. 0.5: the float one within 1e-7, the double one within
// 3e-13 (relative), so the results differ from the library's by rounding only.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

namespace sh {

inline float exp2Fast(float x) {   // -126 .. 127
    x = x < -126.f ? -126.f : (x > 127.f ? 127.f : x);
    const float k = std::floor(x + 0.5f), f = x - k;
    float p = 1.5252734e-5f;
    p = p * f + 1.5403530e-4f; p = p * f + 1.3333558e-3f; p = p * f + 9.6181291e-3f; p = p * f + 5.5504109e-2f;
    p = p * f + 2.4022651e-1f; p = p * f + 6.9314718e-1f; p = p * f + 1.f;
    const int32_t b = ((int32_t)k + 127) << 23;
    float s;
    std::memcpy(&s, &b, 4);
    return p * s;
}
inline double exp2Fast(double x) {   // -1000 .. 1000
    const double big = 0x1.8p52, r = x + big, f = x - (r - big);   // (r's lowest bits: x rounded to a whole number)
    double p = 4.4455382718708e-10;
    p = p * f + 7.0549116208011e-9; p = p * f + 1.0178086009240e-7; p = p * f + 1.3215486790144e-6; p = p * f + 1.5252733804060e-5;
    p = p * f + 1.5403530393382e-4; p = p * f + 1.3333558146428e-3; p = p * f + 9.6181291076285e-3; p = p * f + 5.5504108664822e-2;
    p = p * f + 2.4022650695910e-1; p = p * f + 6.9314718055995e-1; p = p * f + 1.0;
    uint64_t b;
    std::memcpy(&b, &r, 8);
    b = (b + 1023) << 52;
    double s;
    std::memcpy(&s, &b, 8);
    return p * s;
}

}  // namespace sh
