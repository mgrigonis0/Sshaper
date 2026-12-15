# DSP optimisation benches (2026-12-15)

Small standalone benches behind `DSP_OPTIMISATION.md`. No device code is used or changed.

- `sines.cpp`: oscillator bank, 256 sines, 64-sample blocks: today's loop, swapped loops, resonator, Reinsch.
  `clang++ -std=c++17 -O3 -mavx -o sines sines.cpp && ./sines` (also try `-mavx2 -mfma`).
- `lowf.cpp`: accuracy of resonator / Reinsch / rotation at low frequencies. `clang++ -O2 -o lowf lowf.cpp && ./lowf`
- `fm.cpp`: FM carriers, scalar with table cos/sin vs 8 carriers side by side with polynomial sin/cos.
  `clang++ -std=c++17 -O3 -mavx -o fm fm.cpp && ./fm`
- `shimloop.cpp` / `shimfix.cpp`: Sshaper's SHIMMER loop shape today vs with separate restrict pointers; check what
  clang vectorises for both Mac targets:
  `clang++ --target=arm64-apple-macos11 -O3 -c -o /dev/null shimfix.cpp -Rpass='slp-vectorizer|loop-vectorize'`
  (and `--target=x86_64-apple-macos10.13 -mavx`).

The engine-level numbers (SHIMMER fix, AVX2+FMA, FTZ) came from `devices/sshaper/tools/tests/cpu_bench.cpp` with an
output checksum added; the patch is `/mnt/project-files/sshaper/patches/shimmer_simd_15e.patch`.
