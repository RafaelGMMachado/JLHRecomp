/* Copies the table out and returns its count. */
extern char D_00575DD0[];
extern int D_003FAD8C;
extern void FUN_00374a44(void *, const void *, int);

int FUN_001719b8(void *dst)
{
    FUN_00374a44(dst, D_00575DD0, D_003FAD8C * 4);
    return D_003FAD8C;
}
