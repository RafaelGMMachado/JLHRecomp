struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern int D_003FABF8;
extern void FUN_0010a4c8(int, int, int, int, int);
int FUN_001007e0(void *state, struct Args *args)
{
    char buf[0x110];
    int z = args->a3;
    int x = args->a1;
    int y = args->a2;
    FUN_0019d198(buf, state, args->a4);
    FUN_0010a4c8(D_003FABF8, FUN_0019d248(buf), x, y, z);
    return 0;
}
