// FM carriers: today's scalar loop (table cos/sin of the phase push) vs 8 carriers side by side with a polynomial sin/cos
#include <chrono>
#include <cmath>
#include <cstdio>
#include <algorithm>
constexpr int B = 64, NC = 8, NM = 2;
struct CosTable { static constexpr int N = 4096; float v[N + 1]; CosTable() { for (int i = 0; i <= N; i++) v[i] = (float)std::cos(2 * M_PI * i / N); }
  float operator()(double t) const { t -= std::floor(t); const double x = t * N; const int i = (int)x; const float f = (float)(x - i); return v[i] + (v[i + 1] - v[i]) * f; } };
static const CosTable kCosT;
struct Car { float r, y, cc, sn, am; float mr[NM], my[NM], mc[NM], ms[NM], I[NM]; };
__attribute__((noinline)) void today(Car* c, float* out) {
  constexpr float IT = 0.15915494f;
  for (int i = 0; i < NC; i++) { Car& f = c[i];
    for (int j = 0; j < B; j++) { const float r = f.r * f.cc - f.y * f.sn, y = f.r * f.sn + f.y * f.cc; f.r = r; f.y = y; float u = 0;
      for (int q = 0; q < NM; q++) { const float a = f.mr[q] * f.mc[q] - f.my[q] * f.ms[q], b = f.mr[q] * f.ms[q] + f.my[q] * f.mc[q]; f.mr[q] = a; f.my[q] = b; u += f.I[q] * b; }
      const float tu = u * IT, cu = kCosT(tu), su = kCosT(tu - 0.25); out[j] += f.am * (y * cu + r * su); } } }
// sin and cos of 2 pi t (t in turns), t reduced to [-1/4, 1/4] half-turn style; degree 7 / 8 polynomials (Reynolds' coefficients)
static inline void sincos2pi(float t, float& s, float& c) {
  const float a = t * 2; const float r = std::floor(a + a + 0.5f); const float x = r * -0.5f + a; const int q = (int)r;
  const float x2 = x * x;
  float sp = -0x1.2f5992p-1f; sp = sp * x2 + 0x1.466b2p1f; sp = sp * x2 + -0x1.4abbecp2f; sp = sp * x2 + 0x1.921fb6p1f; sp *= x;
  float cp = 0x1.d684aap-3f; cp = cp * x2 + -0x1.55b7cep0f; cp = cp * x2 + 0x1.03c1b8p2f; cp = cp * x2 + -0x1.3bd3ccp2f; cp = cp * x2 + 1.f;
  const float s0 = (q & 1) ? cp : sp, c0 = (q & 1) ? sp : cp;
  s = (q & 2) ? -s0 : s0; c = ((q + 1) & 2) ? -c0 : c0; }
__attribute__((noinline)) void lanes(Car* c, float* out) {
  float r[NC], y[NC], cc[NC], sn[NC], am[NC], mr[NM][NC], my[NM][NC], mc[NM][NC], ms[NM][NC], I[NM][NC];
  for (int i = 0; i < NC; i++) { r[i] = c[i].r; y[i] = c[i].y; cc[i] = c[i].cc; sn[i] = c[i].sn; am[i] = c[i].am;
    for (int q = 0; q < NM; q++) { mr[q][i] = c[i].mr[q]; my[q][i] = c[i].my[q]; mc[q][i] = c[i].mc[q]; ms[q][i] = c[i].ms[q]; I[q][i] = c[i].I[q]; } }
  for (int j = 0; j < B; j++) { float acc[NC];
    for (int i = 0; i < NC; i++) { const float rr = r[i] * cc[i] - y[i] * sn[i], yy = r[i] * sn[i] + y[i] * cc[i]; r[i] = rr; y[i] = yy; float u = 0;
      for (int q = 0; q < NM; q++) { const float a = mr[q][i] * mc[q][i] - my[q][i] * ms[q][i], b = mr[q][i] * ms[q][i] + my[q][i] * mc[q][i]; mr[q][i] = a; my[q][i] = b; u += I[q][i] * b; }
      float su, cu; sincos2pi(u * 0.15915494f, su, cu); acc[i] = am[i] * (yy * cu + rr * su); }
    float t = 0; for (int i = 0; i < NC; i++) t += acc[i]; out[j] += t; }
  for (int i = 0; i < NC; i++) { c[i].r = r[i]; c[i].y = y[i]; for (int q = 0; q < NM; q++) { c[i].mr[q] = mr[q][i]; c[i].my[q] = my[q][i]; } } }
template <class F> double T(F f) { double best = 1e9; for (int t = 0; t < 15; t++) { auto t0 = std::chrono::steady_clock::now(); for (int r = 0; r < 20000; r++) f();
  best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count()); } return best / 20000 * 1e9 / (NC * B); }
int main() { Car c[NC], d[NC]; for (int i = 0; i < NC; i++) { double w = 0.01 * (i + 2); c[i] = {1, 0, (float)cos(w), (float)sin(w), 0.1f};
    for (int q = 0; q < NM; q++) { double wm = 0.013 * (q + 1); c[i].mr[q] = 1; c[i].my[q] = 0; c[i].mc[q] = cos(wm); c[i].ms[q] = sin(wm); c[i].I[q] = 6 + 3 * q; } d[i] = c[i]; }
  float o1[B] = {0}, o2[B] = {0}; double e = 0, s = 0;
  for (int n = 0; n < 750; n++) { for (int j = 0; j < B; j++) o1[j] = o2[j] = 0; today(c, o1); lanes(d, o2); for (int j = 0; j < B; j++) { e += (o1[j] - o2[j]) * (o1[j] - o2[j]); s += o1[j] * o1[j]; } }
  printf("difference table vs polynomial: %.1f dB | ns per carrier-sample: today %.3f, 8 carriers side by side %.3f\n", 10 * log10(e / s), T([&] { today(c, o1); }), T([&] { lanes(d, o2); })); }
