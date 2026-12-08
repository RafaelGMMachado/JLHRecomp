asm(".extern D_003F7EB8, 4");
extern void *D_003F7EB8;
extern char D_00667880[];
extern int FUN_0015ebf8(void);
extern void FUN_0017d3c8(void *);
extern void FUN_00194ed0(void *);
extern void FUN_0017d318(void *);

void FUN_001960e8(void)
{
    if (D_003F7EB8 && !FUN_0015ebf8()) {
        FUN_0017d3c8(D_00667880);
        FUN_00194ed0(D_003F7EB8);
        FUN_0017d318(D_00667880);
    }
}
