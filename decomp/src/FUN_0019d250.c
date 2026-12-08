extern int FUN_003751d8(char *);
extern void FUN_00374ca4(char *, char *);

void FUN_0019d250(char *dst, char *src)
{
    int n = FUN_003751d8(dst);
    if ((unsigned int)(n + FUN_003751d8(src)) < 0x100)
        FUN_00374ca4(dst, src);
}
