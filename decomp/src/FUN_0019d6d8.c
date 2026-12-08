asm(".extern D_003F7F39, 1");
extern void FUN_003750c0(char *, char *);
extern void FUN_00380ec0(int, char *, char *);
extern char D_003D2AE0[];
extern char D_003F7F39;
extern char D_00683340[];

void FUN_0019d6d8(void)
{
    char buf[0xD0];

    if (D_00683340[0] != 0) {
        FUN_003750c0(buf, D_00683340);
        D_00683340[0] = 0;
        FUN_00380ec0(4, D_003D2AE0, buf);
        D_003F7F39 = 0;
    }
}
