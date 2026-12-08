/* Hypothesis: sine of a 16-bit angle (65536 = full turn), odd-polynomial approximation. */
float FUN_00142c98(short a)
{
    float sign = 1.0f;
    float x, x2, x3, x5, x7;
    float r;
    int b = a;
    if ((b ^ (b * 2)) & 0x8000) {
        sign = -1.0f;
        b = (short)(b << 17 >> 17);
    }
    x = (float)b * 4.7936901e-05f;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    r = x - x3 * 0.166665435f + x5 * 0.0083263265f - x7 * 0.000188351027f;
    return sign * (1.0f - 2.0f * r * r);
}
