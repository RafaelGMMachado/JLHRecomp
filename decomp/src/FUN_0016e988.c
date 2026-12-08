extern void FUN_003756a0(char *, char *, int);

void FUN_0016e988(char *o, int mode, char *s)
{
    *(int *)(o + 0x75C) = mode;
    if (s) {
        FUN_003756a0(o + 0x760, s, 0x100);
        o[0x860] = 0;
    } else {
        o[0x760] = 0;
    }
}
