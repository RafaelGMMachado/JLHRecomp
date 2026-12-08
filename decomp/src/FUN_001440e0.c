extern int FUN_00144098(short a, short b, int *out);

/* Hypothesis: steps `a` toward `b` by |a - b| * scale, clamped to [lo, hi] (-1.0f = no limit). */
short FUN_001440e0(short a, short b, float scale, float lo, float hi)
{
    int d;
    int dir = FUN_00144098(a, b, &d);
    float f = d * scale;
    if (lo != -1.0f) {
        if (f < lo)
            f = lo;
    }
    if (hi != -1.0f) {
        if (hi < f)
            f = hi;
    }
    return a + (int)f * dir;
}
