extern void FUN_003750c0(char *, char *);
extern char *FUN_00374dd4(char *, int);

void FUN_001881c0(char *s)
{
    char buf[0x200];

    if (*s == '"') {
        FUN_003750c0(buf, s + 1);
        if (FUN_00374dd4(buf, '"'))
            *FUN_00374dd4(buf, '"') = 0;
        FUN_003750c0(s, buf);
    }
}
