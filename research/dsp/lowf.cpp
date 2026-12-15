// Low-frequency accuracy: one sine at f, blocks of 64, each oscillator re-seeded from an exact phase each block
#include <initializer_list>
// (as the engine would from its phasor); error = the seam steps + drift, against double sin.
#include <cmath>
#include <cstdio>
int main() { const double sr = 48000; const int B = 64;
  for (double f : {20.0, 55.0, 110.0, 440.0, 3000.0, 12000.0}) {
    const double w = 2 * M_PI * f / sr; double e[4] = {0}, s2 = 0;
    const float k = (float)(2 * cos(w)), kr = (float)(4 * sin(w / 2) * sin(w / 2)), c = (float)cos(w), sn = (float)sin(w);
    for (int blk = 0; blk < 7500; blk++) { const double p = blk * B * w;
      float y0 = (float)sin(p - w), y1 = (float)sin(p);               // resonator
      float u = (float)sin(p), v = (float)(sin(p + w) - sin(p));       // Reinsch: u(n+1) = u + v; v -= kr * u(n+1)
      float re = (float)cos(p), im = (float)sin(p);                    // rotation (today)
      for (int j = 0; j < B; j++) { const double ref = sin(p + (j + 1) * w); s2 += ref * ref;
        const float y = k * y1 - y0; y0 = y1; y1 = y; e[0] += (y - ref) * (y - ref);
        u = u + v; v = v - kr * u; e[1] += (u - ref) * (u - ref);
        const float r = re * c - im * sn; im = re * sn + im * c; re = r; e[2] += (im - ref) * (im - ref); } }
    printf("%6.0f Hz: error vs exact, re-seeded each block: resonator %.1f dB, Reinsch %.1f dB, rotation %.1f dB\n", f, 10*log10(e[0]/s2), 10*log10(e[1]/s2), 10*log10(e[2]/s2)); } }
