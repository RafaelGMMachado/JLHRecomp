extern char D_003B64C8[];
extern int D_003F786C;
extern char D_003F7E90;
extern void FUN_0016b7a0(char *);

void FUN_0016c8b8(char *self)
{
    *(char **)(self + 0x64C) = D_003B64C8;
    if (*(int *)(self + 0xDE8)) {
        D_003F786C = 0;
        D_003F7E90 = 0;
    }
    FUN_0016b7a0(self);
}
