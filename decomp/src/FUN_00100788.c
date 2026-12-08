struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern int D_003FABF8;
extern void FUN_00109ca8(int, int, int);
int FUN_00100788(void *state, struct Args *args)
{
    char buf[0x110];
    int x = args->a1;
    FUN_0019d198(buf, state, args->a2);
    FUN_00109ca8(D_003FABF8, x, FUN_0019d240(buf));
    return 0;
}
