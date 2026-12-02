/* Copy of the C reference in src/carma2/common/brucetrk.c */
/* 1 when the whole box is outside one of the planes (n.p + d > 0). */
static int DCColumnOutside_ref(const float* pPlanes, const float* pBox) {
    int i, k;

    for (i = 0; i < 5; i++, pPlanes += 4) {
        float low = 0.0f;

        for (k = 0; k < 3; k++) {
            const float a = pPlanes[k] * pBox[k];
            const float b = pPlanes[k] * pBox[k + 3];

            low = k == 0 ? (a > b ? b : a) : low + (a > b ? b : a);
        }
        if (low + pPlanes[3] > 0.0f) {
            return 1;
        }
    }
    return 0;
}
