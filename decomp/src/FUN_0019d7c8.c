extern void FUN_0019c6e0(void *, int);
extern void FUN_0019d928(void *);

char *FUN_0019d7c8(char *self)
{
    char *p = self + 0x80;
    int i = 0x1F;
again:
    FUN_0019c6e0(p, 0);
    i--;
    p += 0x104;
    if (i != -1)
        goto again;
    *(int *)(self + 0x2100) = 0;
    FUN_0019d928(self);
    return self;
}
