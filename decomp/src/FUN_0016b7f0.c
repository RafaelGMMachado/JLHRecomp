#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Logs two objects. */
extern char D_003CF920[];
extern int D_003F736C;
extern void FUN_00380ec0(int, const char *, int, int, void *, int, void *);

void FUN_0016b7f0(char *a, char *b)
{
    FUN_00380ec0(0x800000, D_003CF920, D_003F736C, FLD(int, a, 0x52C), a, FLD(int, b, 0x52C), b);
}
