// Sshaper (15f, DSP_OPTIMISATION.md 10.4): flush denormals to zero while the engine renders, and put the CPU's own
// setting back after, so the host's audio thread is left as it was. Numbers under ~1e-38 (the last of a decaying glide
// or filter memory) can cost ~100x per operation on Intel; with this they become 0. Nothing audible changes (they are
// 700 dB under full scale).
#pragma once
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
#include <xmmintrin.h>
#endif
#include <cstdint>

namespace sh {

struct NoDenormals {
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
    unsigned old;
    NoDenormals() : old(_mm_getcsr()) { _mm_setcsr(old | 0x8040u); }   // FTZ (bit 15) + DAZ (bit 6)
    ~NoDenormals() { _mm_setcsr(old); }
#elif defined(__aarch64__)
    uint64_t old;
    NoDenormals() { __asm__ volatile("mrs %0, fpcr" : "=r"(old)); const uint64_t f = old | (1ull << 24); __asm__ volatile("msr fpcr, %0" ::"r"(f)); }   // FZ (bit 24)
    ~NoDenormals() { __asm__ volatile("msr fpcr, %0" ::"r"(old)); }
#else
    NoDenormals() {}
#endif
    NoDenormals(const NoDenormals&) = delete;
    NoDenormals& operator=(const NoDenormals&) = delete;
};

}  // namespace sh
