struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern int FUN_0019d2d8(int);
extern void FUN_0019d3c0(int, int);
int FUN_00101b28(void *state, struct Args *args)
{
    char buf[0x110];
    int v;
    FUN_0019d198(buf, state, args->a1);
    v = FUN_0019d2d8(FUN_0019d240(buf));
    v += args->a2;
    FUN_0019d3c0(FUN_0019d240(buf), v);
    return v;
}
