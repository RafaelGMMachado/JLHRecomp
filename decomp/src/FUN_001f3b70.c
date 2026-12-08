extern char D_003B8268[];
extern void FUN_0011b3b8(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001f60e8(char *, int);

void FUN_001f3b70(char *self, int flags)
{
    *(char **)(self + 8) = D_003B8268;
    FUN_001f60e8(self + 0x38, 2);
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
