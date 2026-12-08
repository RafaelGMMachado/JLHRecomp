#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Mode 0, restart the timer and log. */
extern int D_003F736C;
extern void FUN_0016fe88(void *, int);
extern void FUN_0016b830(void *);

void FUN_0016fef0(char *o)
{
    FUN_0016fe88(o, 0);
    FLD(int, o, 0x650) = D_003F736C;
    FUN_0016b830(o);
}
