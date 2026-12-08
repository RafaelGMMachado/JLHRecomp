asm(".extern D_003F7CB4, 4");
extern int D_003F7CB4;
extern void FUN_0017c7e8(void);

void FUN_0017c738(int a, int b)
{
    D_003F7CB4--;
    if (b & 1)
        FUN_0017c7e8();
}
