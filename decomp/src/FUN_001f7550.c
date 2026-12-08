extern char D_003B8D38[];
extern void FUN_00108510(char *, int);
extern void FUN_002bf3d8(char *, int);
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);

void FUN_001f7550(char *self, int flags)
{
    *(char **)self = D_003B8D38;
    FUN_00108510(self + 0x90, 2);
    FUN_002bf3d8(self + 0x60, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
