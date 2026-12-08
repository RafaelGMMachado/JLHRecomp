#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Logs one object. */
extern char D_003CF978[];
extern int D_003F736C;
extern void FUN_00380ec0(int, const char *, int, int, void *);

void FUN_0016b830(char *a)
{
    FUN_00380ec0(0x800000, D_003CF978, D_003F736C, FLD(int, a, 0x52C), a);
}
