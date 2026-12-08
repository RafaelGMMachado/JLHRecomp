asm(".extern D_003FADA0, 4");
asm(".extern D_003F7AE8, 4");
extern int D_003FADA0;
extern int D_003F7AE8;
extern char D_003F7AF0[];
extern char D_00575E50[];
extern void FUN_00171e18(char *);
extern void FUN_00171e78();
extern void FUN_00171f18();
extern void FUN_00376be0(void (*)());
extern void FUN_00148240(void (*)(), int, char *, int);

char *FUN_00171ea0(void)
{
    if (D_003FADA0 == 0) {
        FUN_00171e18(D_00575E50);
        D_003FADA0 = 1;
        FUN_00376be0(FUN_00171e78);
    }
    if (D_003F7AE8 == 0) {
        FUN_00148240(FUN_00171f18, 0x7D, D_003F7AF0, 0);
        D_003F7AE8 = 1;
    }
    return D_00575E50;
}
