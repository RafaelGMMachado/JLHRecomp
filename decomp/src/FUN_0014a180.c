extern char D_003B5808[];
extern void FUN_0017b458(int);
extern void FUN_00174b78(void *);
extern void FUN_001730e0(void *, int);
extern void FUN_001887d0(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_0014a180(char *self, int flags)
{
    *(char **)self = D_003B5808;
    if (self[0x7B])
        FUN_0017b458(*(int *)(self + 0x4B0));
    FUN_00174b78(self + 0x4B4);
    FUN_001730e0(self + 0x8C, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
