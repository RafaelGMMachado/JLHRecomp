extern void FUN_0019a3e0(void *);

char *FUN_0019a418(char *self)
{
    char *p = self + 0x28;
    int i = 1;
again:
    FUN_0019a3e0(p);
    i--;
    p += 0xC8;
    if (i != -1)
        goto again;
    return self;
}
