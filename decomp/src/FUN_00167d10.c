extern char D_00575A18[];
extern char D_003CE8E0[];
extern int FUN_00378d18(char *, char *);
extern int FUN_00376cc0(char *);

int FUN_00167d10(void)
{
    char *p = D_00575A18;

    if (p) {
        if (!p[9])
            return -1;
    } else {
        if (!p[9])
            return -1;
    }
    if (!FUN_00378d18(p + 9, D_003CE8E0))
        return 0;
    return FUN_00376cc0(p + 0xA);
}
