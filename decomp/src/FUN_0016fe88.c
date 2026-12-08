#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Sets a mode; leaving mode 1 restarts the timer. */
extern int D_003F736C;

void FUN_0016fe88(char *o, int m)
{
    if (FLD(int, o, 0x668) == 1 && m == 0)
        FLD(int, o, 0x650) = D_003F736C;
    FLD(int, o, 0x668) = m;
}
