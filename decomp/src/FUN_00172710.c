extern int D_003F7B08;
extern short D_003FADC0, D_003FADC2, D_003FADC4, D_003FADC6;
extern short D_003FADC8, D_003FADCA, D_003FADCC, D_003FADCE;
asm(".extern D_003F7B08, 4");

void FUN_00172710(void)
{
    D_003F7B08 = 1;
    D_003FADC6 = 0;
    D_003FADC4 = 0;
    D_003FADC2 = 0;
    D_003FADC0 = 0;
    D_003FADCE = 0;
    D_003FADCC = 0;
    D_003FADCA = 0;
    D_003FADC8 = 0;
}
