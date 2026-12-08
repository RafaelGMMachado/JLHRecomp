asm(".extern D_003F6FFE, 1");
extern char D_003F6FFE;
extern char D_003CA4A8[];
extern void FUN_00350a48(char *, char);

void FUN_00118290(void)
{
    FUN_00350a48(D_003CA4A8, ++D_003F6FFE);
}
