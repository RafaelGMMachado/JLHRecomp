extern char D_003B6580[];
extern void FUN_00174b78(char *);
extern void FUN_0016b7a0(char *, int);

void FUN_0016bea0(char *self, int flags)
{
    *(char **)(self + 0x64C) = D_003B6580;
    FUN_00174b78(self + 0x7AC);
    FUN_0016b7a0(self, flags);
}
