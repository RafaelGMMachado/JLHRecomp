/* Clamps v to 0..5 through pointer-returning inline max/min (keeps the values on the stack). */
extern void FUN_001abe00(int, int);
static __inline__ int *pmax(int *a, int *b) { return *a < *b ? b : a; }
static __inline__ int *pmin(int *a, int *b) { return *b < *a ? b : a; }
void FUN_001111e0(unsigned char *o, int v)
{
    int i;
    *o |= 0x80;
    { int lo = 0, hi = 5; v = *pmin(pmax(&v, &lo), &hi); }
    for (i = 0; i < 15; i++) {
        FUN_001abe00(i, v);
    }
}
