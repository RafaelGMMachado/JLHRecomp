struct O {
    char pad0[0xDC];
    unsigned char n;
    char pad1[3];
    int a[4];
    int b[4];
};
extern void FUN_00325e20(void *, int);

void FUN_0019cd88(struct O *o)
{
    int i = 0;

    if (o->n != 0) {
again:
        do { } while (0);
        if (*(int *)((char *)o + i * 4 + 0xF0) != 0)
            FUN_00325e20((char *)o + 8, *(int *)((char *)o + i * 4 + 0xE0));
        i++;
        if (i < o->n)
            goto again;
    }
    o->n = 0;
}
