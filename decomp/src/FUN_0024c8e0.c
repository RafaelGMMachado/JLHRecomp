extern char D_003BBAF8[];
extern char D_003E0B40[];
extern int D_003F736C;
extern void FUN_00380ec0(int, char *, int);
extern void FUN_00174b78(char *);
extern void FUN_0019f3d0(char *, int);
extern void FUN_0017b3b0(char *);

void FUN_0024c8e0(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003BBAF8;
    FUN_00380ec0(0x800000, D_003E0B40, D_003F736C);
    FUN_00174b78(self + 0x6C);
    FUN_00174b78(self + 0x34);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
