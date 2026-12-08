extern void FUN_0019a470(int);
extern int FUN_0019a030(void);
extern void FUN_0019a118(void);
extern int D_003FAD58;
extern int D_003FB004;

void FUN_0019bdc0(void)
{
    D_003FB004 = 1;
    D_003FAD58 = 1;
    FUN_0019a470(1);
    if (FUN_0019a030() != -1)
        FUN_0019a118();
}
