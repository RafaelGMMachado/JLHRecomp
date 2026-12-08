extern int D_003FAEC0;
extern char D_003FAE4C[8];
extern void FUN_0017a2b8(void);
extern void FUN_0017a800(int, int, int, int);
extern void FUN_0017a7c0(void *);

void FUN_00179dc0(void)
{
    FUN_0017a2b8();
    if (D_003FAEC0) {
        FUN_0017a800(1, 0, 0, 0);
        FUN_0017a7c0(D_003FAE4C);
    }
}
