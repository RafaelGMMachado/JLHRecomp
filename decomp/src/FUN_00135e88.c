/* Hypothesis: scales a float of the second object when a flag is set. */
extern int FUN_0025a298(void *);
extern int FUN_00188fc8(int);

void FUN_00135e88(char *self, char *o)
{
    if (FUN_00188fc8(FUN_0025a298(o + 4)) & 0x100000)
        *(float *)(o + 8) *= *(float *)(self + 0xC);
}
