/* Hypothesis: create a 0x10-byte object, store it in a global and register it. */
extern int D_003F7EB8;
extern char D_003D1FF0[];
extern int FUN_0017b478(int, void *);
extern void FUN_00193cf8(int);

void FUN_001960b8(void)
{
    int p = FUN_0017b478(0x10, D_003D1FF0);
    D_003F7EB8 = p;
    FUN_00193cf8(p);
}
