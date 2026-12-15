void shimFix(int n, float* __restrict re, float* __restrict im, const float* __restrict cc, const float* __restrict sn,
             float* __restrict re2, float* __restrict im2, const float* __restrict cc2, const float* __restrict sn2,
             float* __restrict am, const float* __restrict da, float* __restrict acA, float* __restrict acB) {
    for (int i = 0; i < n; i += 8)
        for (int q = 0; q < 8; q++) {
            const int x = i + q;
            const float r = re[x] * cc[x] - im[x] * sn[x], y = re[x] * sn[x] + im[x] * cc[x];
            const float r2 = re2[x] * cc2[x] - im2[x] * sn2[x], y2 = re2[x] * sn2[x] + im2[x] * cc2[x];
            re[x] = r; im[x] = y; re2[x] = r2; im2[x] = y2;
            acA[q] += y * am[x]; acB[q] += y2 * am[x];
            am[x] += da[x];
        }
}
