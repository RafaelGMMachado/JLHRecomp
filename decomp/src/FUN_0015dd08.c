extern char D_003B5F38[];
extern void FUN_00385c68(void *, int);
extern void FUN_00385b98(void *, int);
extern void FUN_00385800(void *, int);
extern void FUN_0015e490(void *, int);
extern void FUN_0017b458(void *);

void FUN_0015dd08(char *self, int flags)
{
    *(char **)self = D_003B5F38;
    FUN_00385c68(self + 0x5C, 2);
    FUN_00385b98(self + 0x18, 2);
    FUN_00385800(self + 4, 2);
    FUN_0015e490(self, 0);
    if (flags & 1)
        FUN_0017b458(self);
}
