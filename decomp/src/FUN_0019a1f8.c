extern int D_003FAFFC;
extern signed char D_003FAFE2;
extern char D_003D2410[];
extern void FUN_0019a020(int);
extern void FUN_0019a028(int);
extern void FUN_0019b718(void);
extern void FUN_00148240(void *, int, void *, int);

void FUN_0019a1f8(int a)
{
    D_003FAFFC = 0;
    D_003FAFE2 = 0;
    FUN_0019a020(0);
    FUN_0019a028(a);
    FUN_00148240(FUN_0019b718, 0x37, D_003D2410, 2);
}
