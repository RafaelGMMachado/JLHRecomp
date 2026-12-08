extern int D_003FAFE4;
extern int D_003FB008;
extern int D_003FAFE8;
extern signed char D_003FAFE2;
extern int D_003F7EE8;
extern char D_003F7EF0[];
extern void FUN_00147c78(int);
extern void FUN_0019a020(int);
extern void FUN_0019a028(int);
extern void FUN_0019b528(void);
extern void FUN_00148240(void *, int, void *, int);

int FUN_0019a178(int a, int b)
{
    D_003FAFE4 = 1;
    D_003FB008 = b;
    D_003FAFE8 = 0;
    D_003FAFE2 = 0;
    D_003F7EE8 = 0;
    FUN_00147c78(0x3C);
    FUN_0019a020(0);
    FUN_0019a028(a);
    FUN_00148240(FUN_0019b528, 0x37, D_003F7EF0, 2);
    return 1;
}
