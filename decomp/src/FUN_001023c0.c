extern unsigned long D_003F7D88;
extern char D_003FA8F9;
extern void func_001023B8(void);
extern void FUN_00182700(void (*)(void));
int FUN_001023c0(void)
{
    unsigned long old = D_003F7D88;
    D_003FA8F9 = 1;
    D_003F7D88 = (unsigned long)0xE009 << 20;
    FUN_00182700(func_001023B8);
    D_003F7D88 = old;
    return !D_003FA8F9;
}
