extern int D_003FAAFC;
extern int FUN_0014d410(int, int, int);
extern void FUN_00148600(char *, int);
extern void FUN_0014e6d8(int, int, char *, int);

void FUN_0014dc30(int x, int y, int str, int c)
{
    char buf[0x800];
    x -= FUN_0014d410(D_003FAAFC, str, c) >> 1;
    FUN_00148600(buf, str);
    FUN_0014e6d8(x, y, buf, c);
}
