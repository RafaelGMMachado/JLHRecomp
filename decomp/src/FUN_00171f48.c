extern void FUN_0019d108(char *, int);
extern void FUN_0019d150(char *);

int FUN_00171f48(int a, char *o, int c)
{
    int n = *(unsigned short *)(o + 0xC);

    *(short *)(o + 0xC) = n + 1;
    if (c == 0)
        return 0;
    FUN_0019d108(o, n);
    FUN_0019d150(o);
}
