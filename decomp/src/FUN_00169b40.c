extern void func_001694A0(void);
extern void FUN_001694f0(void);
extern char D_003F79A8[];
extern char D_003CF1B8[];
extern void FUN_00148240(void *, int, char *, int);

void FUN_00169b40(void)
{
    FUN_00148240((char *)func_001694A0, 0x32, D_003F79A8, 0);
    FUN_00148240(FUN_001694f0, 0x33, D_003CF1B8, 1);
}
