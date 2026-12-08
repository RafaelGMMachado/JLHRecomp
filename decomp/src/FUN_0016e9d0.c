extern char D_003B6348[];
extern void FUN_0016b700(char *);

char *FUN_0016e9d0(char *self)
{
    FUN_0016b700(self);
    *(char **)(self + 0x64C) = D_003B6348;
    *(int *)(self + 0x534) = 2;
    *(int *)(self + 0x6AC) = 0;
    *(int *)(self + 0x7C4) = 0;
    self[0x6B0] = 0;
    *(int *)(self + 0x7C0) = 0;
    *(int *)(self + 0x7B4) = 0;
    *(int *)(self + 0x7B8) = 0;
    *(int *)(self + 0x7BC) = 0;
    return self;
}
