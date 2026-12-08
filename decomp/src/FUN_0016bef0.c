extern int D_003F78D4;
extern char D_003CFA20[];
extern char D_003CFA38[];
extern int *FUN_00175c30(int, char *, int);

void FUN_0016bef0(char *o)
{
    int t;

    t = FUN_00175c30(D_003F78D4, D_003CFA20, 1)[1];
    *(int *)(o + 0x758) = t;
    t = FUN_00175c30(D_003F78D4, o + 0x654, 1)[1];
    *(int *)(o + 0x75C) = t;
    t = FUN_00175c30(D_003F78D4, D_003CFA38, 1)[1];
    *(int *)(o + 0x7A8) = t;
}
