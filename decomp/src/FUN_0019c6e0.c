extern void FUN_0038abc0(void *);
extern void FUN_00374bec(void *, int, int);
extern void FUN_003756a0(void *, char *, int);
extern char D_003B70B8[];

char *FUN_0019c6e0(char *self, char *name)
{
    FUN_0038abc0(self);
    *(char **)self = D_003B70B8;
    *(int *)(self + 4) = 0;
    *(int *)(self + 0x100) = 0;
    *(int *)(self + 0xD8) = 1;
    FUN_00374bec(self + 8, 0, 0x8C);
    if (name) {
        FUN_003756a0(self + 0x94, name, 0x40);
        self[0xD4] = 0;
    } else {
        self[0x94] = 0;
    }
    return self;
}
