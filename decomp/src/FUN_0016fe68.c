#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Starts a timer. */
extern int D_003F736C;

void FUN_0016fe68(char *o, int a, int b)
{
    FLD(int, o, 0x658) = a;
    FLD(int, o, 0x664) = b;
    FLD(int, o, 0x650) = D_003F736C;
    FLD(int, o, 0x654) = 0;
}
