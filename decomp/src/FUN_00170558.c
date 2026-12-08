extern char D_003B6278[];
extern void FUN_00386558(char *, int);

char *FUN_00170558(char *self)
{
    *(char **)(self + 0x24) = D_003B6278;
    FUN_00386558(self, 0x19);
    *(int *)(self + 0x14) = 1;
    *(int *)(self + 0x1C) = 0;
    *(int *)(self + 0x20) = 0;
    return self;
}
