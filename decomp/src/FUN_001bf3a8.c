extern short FUN_001be750(void *, int, int);
extern float FUN_001becc8(void *, int);

void FUN_001bf3a8(void *o, short *out, float *f, int a, int b)
{
    *out = FUN_001be750(o, a, b);
    if (-1.0f < *f)
        *f = FUN_001becc8(o, a);
}
