#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>
#include <algorithm>
constexpr int B = 64, NS = 256;
struct Bank { alignas(64) float re[NS], im[NS], cc[NS], sn[NS], am[NS], da[NS], gl[NS], gr[NS], k[NS], cB[NS], sB[NS]; };
static void init(Bank& b) { std::mt19937 g(1); std::uniform_real_distribution<double> u(0, 1);
  for (int i = 0; i < NS; i++) { double w = 2 * M_PI * 55.0 * (i + 1) / 48000; if (w > 2.5) w = 0.01 + u(g); double p = 2 * M_PI * u(g);
    b.re[i] = cos(p); b.im[i] = sin(p); b.cc[i] = cos(w); b.sn[i] = sin(w); b.am[i] = .5f / (i + 1); b.da[i] = 1e-7f; b.gl[i] = .7f; b.gr[i] = .7f;
    b.k[i] = 2 * cos(w); b.cB[i] = cos(B * w); b.sB[i] = sin(B * w); } }
template <int W> __attribute__((noinline)) void rot(Bank& b, float* out) {
  alignas(64) float acc[B][W]; std::memset(acc, 0, sizeof acc);
  for (int i = 0; i < NS; i += W) { float re[W], im[W], cc[W], sn[W], am[W], da[W];
    for (int q = 0; q < W; q++) { re[q] = b.re[i+q]; im[q] = b.im[i+q]; cc[q] = b.cc[i+q]; sn[q] = b.sn[i+q]; am[q] = b.am[i+q]; da[q] = b.da[i+q]; }
    for (int j = 0; j < B; j++) for (int q = 0; q < W; q++) { const float r = re[q]*cc[q] - im[q]*sn[q], y = re[q]*sn[q] + im[q]*cc[q]; re[q] = r; im[q] = y; acc[j][q] += y*am[q]; am[q] += da[q]; }
    for (int q = 0; q < W; q++) { b.re[i+q] = re[q]; b.im[i+q] = im[q]; b.am[i+q] = am[q]; } }
  for (int j = 0; j < B; j++) { float s = 0; for (int q = 0; q < W; q++) s += acc[j][q]; out[j] += s; } }
template <int W> __attribute__((noinline)) void res(Bank& b, float* out) {
  alignas(64) float acc[B][W]; std::memset(acc, 0, sizeof acc);
  for (int i = 0; i < NS; i += W) { float y0[W], y1[W], k[W], am[W], da[W];
    for (int q = 0; q < W; q++) { const int x = i+q; y1[q] = b.im[x]; y0[q] = b.im[x]*b.cc[x] - b.re[x]*b.sn[x]; k[q] = b.k[x]; am[q] = b.am[x]; da[q] = b.da[x]; }
    for (int j = 0; j < B; j++) for (int q = 0; q < W; q++) { const float y = k[q]*y1[q] - y0[q]; y0[q] = y1[q]; y1[q] = y; acc[j][q] += y*am[q]; am[q] += da[q]; }
    for (int q = 0; q < W; q++) { const int x = i+q; const float r = b.re[x]*b.cB[x] - b.im[x]*b.sB[x], y = b.re[x]*b.sB[x] + b.im[x]*b.cB[x]; b.re[x] = r; b.im[x] = y; b.am[x] = am[q]; } }
  for (int j = 0; j < B; j++) { float s = 0; for (int q = 0; q < W; q++) s += acc[j][q]; out[j] += s; } }

template <int W> __attribute__((noinline)) void reinsch(Bank& b, float* out) {
  alignas(64) float acc[B][W]; std::memset(acc, 0, sizeof acc);
  for (int i = 0; i < NS; i += W) { float u[W], v[W], k[W], am[W], da[W];
    for (int q = 0; q < W; q++) { const int x = i+q; u[q] = b.im[x]; v[q] = b.im[x]*b.cc[x] + b.re[x]*b.sn[x] - b.im[x]; k[q] = 2 - b.k[x]; am[q] = b.am[x]; da[q] = b.da[x]; }
    for (int j = 0; j < B; j++) for (int q = 0; q < W; q++) { u[q] += v[q]; v[q] -= k[q]*u[q]; acc[j][q] += u[q]*am[q]; am[q] += da[q]; }
    for (int q = 0; q < W; q++) { const int x = i+q; const float r = b.re[x]*b.cB[x] - b.im[x]*b.sB[x], y = b.re[x]*b.sB[x] + b.im[x]*b.cB[x]; b.re[x] = r; b.im[x] = y; b.am[x] = am[q]; } }
  for (int j = 0; j < B; j++) { float s = 0; for (int q = 0; q < W; q++) s += acc[j][q]; out[j] += s; } }
// today's shape, for the baseline
__attribute__((noinline)) void today(int n, float* __restrict re, float* __restrict im, const float* __restrict cc, const float* __restrict sn, float* __restrict am, const float* __restrict da, float* __restrict o) {
  for (int j = 0; j < B; j++) { float a[8] = {0,0,0,0,0,0,0,0};
    for (int i = 0; i < n; i += 8) for (int q = 0; q < 8; q++) { const int x = i+q; const float r = re[x]*cc[x] - im[x]*sn[x], y = re[x]*sn[x] + im[x]*cc[x]; re[x] = r; im[x] = y; a[q] += y*am[x]; am[x] += da[x]; }
    float s = 0; for (int q = 0; q < 8; q++) s += a[q]; o[j] += s; } }
__attribute__((noinline)) void todayS(int n, float* __restrict re, float* __restrict im, const float* __restrict cc, const float* __restrict sn, float* __restrict am, const float* __restrict da, const float* __restrict gl, const float* __restrict gr, float* __restrict o, float* __restrict o2) {
  for (int j = 0; j < B; j++) { float a[8] = {0,0,0,0,0,0,0,0}, c[8] = {0,0,0,0,0,0,0,0};
    for (int i = 0; i < n; i += 8) for (int q = 0; q < 8; q++) { const int x = i+q; const float r = re[x]*cc[x] - im[x]*sn[x], y = re[x]*sn[x] + im[x]*cc[x]; re[x] = r; im[x] = y; const float v = y*am[x]; a[q] += v*gl[x]; c[q] += v*gr[x]; am[x] += da[x]; }
    float s = 0, t = 0; for (int q = 0; q < 8; q++) { s += a[q]; t += c[q]; } o[j] += s; o2[j] += t; } }
template <class F> double T(F f) { double best = 1e9; for (int t = 0; t < 15; t++) { auto t0 = std::chrono::steady_clock::now(); for (int r = 0; r < 4000; r++) f();
  best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count()); } return best / 4000 * 1e9 / (NS * B); }
int main() { Bank b; init(b); float o[B] = {0}, o2[B] = {0};
  printf("reinsch8 %.3f reinsch16 %.3f reinsch32 %.3f | ", T([&]{ reinsch<8>(b, o); }), T([&]{ reinsch<16>(b, o); }), T([&]{ reinsch<32>(b, o); }));
  printf("today %.3f | todayStereo %.3f | rot8 %.3f rot16 %.3f rot32 %.3f | res8 %.3f res16 %.3f res32 %.3f  (ns per sine-sample)\n",
    T([&]{ today(NS, b.re, b.im, b.cc, b.sn, b.am, b.da, o); }), T([&]{ todayS(NS, b.re, b.im, b.cc, b.sn, b.am, b.da, b.gl, b.gr, o, o2); }),
    T([&]{ rot<8>(b, o); }), T([&]{ rot<16>(b, o); }), T([&]{ rot<32>(b, o); }), T([&]{ res<8>(b, o); }), T([&]{ res<16>(b, o); }), T([&]{ res<32>(b, o); })); }
