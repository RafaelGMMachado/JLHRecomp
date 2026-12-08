/* Registers two code addresses and keeps the handles. */
extern char func_00167EC8[];
extern char func_00169DD0[];
extern int D_003FAD64;
extern int D_003FAD5C;
extern int FUN_00181688(void *);

void FUN_00169b00(void)
{
    D_003FAD64 = FUN_00181688(func_00167EC8);
    D_003FAD5C = FUN_00181688(func_00169DD0);
}
