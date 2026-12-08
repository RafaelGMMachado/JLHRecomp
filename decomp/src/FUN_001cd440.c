extern int D_003FABC4;
extern int D_003F736C;
extern char D_003D79D8[];
extern void FUN_00380ec0(int, char *);
extern void FUN_001cce40(void);

void FUN_001cd440(void)
{
    if (D_003FABC4 != D_003F736C) {
        FUN_00380ec0(0x40000, D_003D79D8);
        FUN_001cce40();
        D_003FABC4 = D_003F736C;
    }
}
