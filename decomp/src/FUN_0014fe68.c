extern int D_003FAB5C;
extern int D_003FAB40;
extern float D_003F7F80;
extern char D_00572870[];
asm(".extern D_003FAB40, 4");
asm(".extern D_003F7F80, 4");
extern int FUN_0031c578(void);
extern void FUN_0031c540(int);
extern void FUN_0031c5a8(char *);
extern void FUN_0031c5f8(float);

void FUN_0014fe68(void)
{
    if (FUN_0031c578())
        FUN_0031c540(1);
    D_003FAB5C = 0;
    D_003FAB40 = 0;
    FUN_0031c5a8(D_00572870);
    FUN_0031c5f8(D_003F7F80);
}
