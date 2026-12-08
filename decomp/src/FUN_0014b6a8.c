/* Init, then registers FUN_0014be00 with a name table. */
extern void FUN_0014b5a0(void);
extern void FUN_0014be00(void);
extern char D_003CBBF8[];
extern void FUN_00148240(void (*)(void), int, char *, int);

void FUN_0014b6a8(void)
{
    FUN_0014b5a0();
    FUN_00148240(FUN_0014be00, 0x1C, D_003CBBF8, 1);
}
