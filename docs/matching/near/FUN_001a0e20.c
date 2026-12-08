extern char D_0069B288[];
extern int D_0069B2C0[];
extern char D_0069B300[];
extern void FUN_00374a44(char *);
extern void FUN_00351b10(char *, int, int, char *, int, int *, int, int, int);

int FUN_001a0e20(int a0, int a1, int a2)
{
    FUN_00374a44(D_0069B300);
    FUN_00351b10(D_0069B288, a0, 0, D_0069B300, a2, D_0069B2C0, 0x40, 0, 0);
    return D_0069B2C0[0];
}
