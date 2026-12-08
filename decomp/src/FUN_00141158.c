/* Hypothesis: cubic Hermite interpolation. */
float FUN_00141158(float t, float p0, float p1, float m0, float m1)
{
    float t2 = t * t;
    float t3 = t2 * t;
    return (2.0f * t3 - 3.0f * t2) * p0 + p0 + (-2.0f * t3 + 3.0f * t2) * p1
        + (t3 - 2.0f * t2 + t) * m0 + (t3 - t2) * m1;
}
