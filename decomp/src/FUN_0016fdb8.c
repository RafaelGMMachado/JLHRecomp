extern char D_003B62A8[];
extern void FUN_0016b700(char *);
extern void FUN_003837c8(char *, float);
extern void FUN_0016ba20(char *, int);

char *FUN_0016fdb8(char *self)
{
    FUN_0016b700(self);
    *(char **)(self + 0x64C) = D_003B62A8;
    FUN_003837c8(self + 0x650, 0.0f);
    *(int *)(self + 0x658) = 0;
    *(int *)(self + 0x664) = 0;
    *(int *)(self + 0x668) = 0;
    *(int *)(self + 0x66C) = 0;
    *(int *)(self + 0x534) = 0;
    FUN_0016ba20(self, 0x80);
    return self;
}
