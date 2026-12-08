struct vent { short delta; short index; void (*fn)(void *, char *, int); };
extern char *D_003F7540;
extern char D_003D0070[];
extern void FUN_0015e4c0(void);
extern void FUN_001a74d8(char *, char *);

void FUN_00171a88(int a)
{
    char buf[0x10];
    char *o;
    struct vent *v;

    if (D_003F7540 == 0)
        FUN_0015e4c0();
    o = D_003F7540;
    v = (struct vent *)(*(char **)o + 0xC0);
    {
        char *self = o + v->delta;
        FUN_001a74d8(buf, D_003D0070);
        v->fn(self, buf, a);
    }
}
