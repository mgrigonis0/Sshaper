// Sshaper: which of a lane's Seq steps play (LENGTH, user 12-25: "say 64 possible steps, but length of four would just repeat the
// same 4"). OFFSET picks the step they start from, LENGTH how many repeat from there, around the lane's end. The engine, the points'
// view and the wrapper all count them here (sshaper.edit.js draws the same).
#pragma once
#include <algorithm>
#include <cmath>

namespace sh {

constexpr int SEQ_MAX = 64;   // the most steps on a lane

// the step a share of the lane (0 .. 1, around) starts from
inline int seqStart(double share, int n) {
    if (n < 1) return 0;
    share -= std::floor(share);
    return std::min(n - 1, (int)std::floor(share * n + 1e-4));
}
// how many steps repeat (length 0, or past the lane's steps: all of them)
inline int seqCount(int length, int n) { return length < 1 || length >= n ? n : length; }
inline bool seqPlays(int i, int start, int length, int n) { return n > 0 && ((i - start) % n + n) % n < seqCount(length, n); }

// OFFSET (0 .. 1, the lane's own) after the lane went from n steps to m, on the step it was on: that step is number k now (k < 0: its
// number stays, as when steps are added). It stays a share, and as it is where it still lands there
inline double seqKeep(double off, int n, int m, int k = -1) {
    if (n < 1 || m < 1) return off;
    off = std::max(0.0, std::min(1.0, off));
    auto at = [&](int c) { return std::min(c - 1, (int)std::floor(off * c + 1e-4)); };   // (100 %: the last step)
    if (k < 0) k = at(n);
    k = std::min(k, m - 1);
    return at(m) == k ? off : (double)k / m;
}

}  // namespace sh
