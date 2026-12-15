// today's SHIMMER (WIDTH 0) loop shape: both copies indexed from one array (x and ps8 + x)
void shimToday(int ps8, float* re, float* im, float* cc, float* sn, float* am, float* da, float* acA, float* acB) {
    for (int i = 0; i < ps8; i += 8)
        for (int q = 0; q < 8; q++) {
            const int x = i + q, x2 = ps8 + i + q;
            const float r = re[x] * cc[x] - im[x] * sn[x], y = re[x] * sn[x] + im[x] * cc[x];
            const float r2 = re[x2] * cc[x2] - im[x2] * sn[x2], y2 = re[x2] * sn[x2] + im[x2] * cc[x2];
            re[x] = r; im[x] = y; re[x2] = r2; im[x2] = y2;
            acA[q] += y * am[x]; acB[q] += y2 * am[x];
            am[x] += da[x];
        }
}
