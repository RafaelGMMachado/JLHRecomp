extern int D_003FABC4;
extern int D_003F736C;
extern void FUN_001cce40(void);
extern void FUN_001ccd58(int);
extern void FUN_001cccc8(int);

void FUN_001cd1e0(int a)
{
    int i;

    if (D_003FABC4 != D_003F736C) {
        FUN_001cce40();
        i = 0;
    loop:
        FUN_001ccd58(i);
        if (++i < 2)
            goto loop;
        FUN_001cccc8(a);
        D_003FABC4 = D_003F736C;
    }
}
