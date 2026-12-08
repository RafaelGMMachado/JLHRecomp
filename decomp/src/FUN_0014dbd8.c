extern void FUN_00148600(char *, int);
extern void FUN_0014e6b8(int, int, char *, int);

void FUN_0014dbd8(int x, int y, int str, int c)
{
    char buf[0x800];
    FUN_00148600(buf, str);
    FUN_0014e6b8(x, y, buf, c);
}
