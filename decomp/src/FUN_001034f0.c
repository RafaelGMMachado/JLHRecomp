struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern void FUN_00184030(int, void **, int);
extern void FUN_00182110(void *);
int FUN_001034f0(void *state, struct Args *args)
{
    void *list[0x1C];
    char buf[0x110];
    void **p;
    FUN_0019d198(buf, state, args->a1);
    FUN_00184030(FUN_0019d240(buf), list, 0x19);
    p = list;
    if (*p) {
    again:
        FUN_00182110(*p++);
        if (*p) goto again;
    }
    return 0;
}
