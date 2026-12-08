struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern int D_003FABF8;
extern void FUN_0010a558(int, int, int, int);
int FUN_00100858(void *state, struct Args *args)
{
    char buf[0x110];
    int y = args->a2;
    int x = args->a1;
    FUN_0019d198(buf, state, args->a3);
    FUN_0010a558(D_003FABF8, FUN_0019d248(buf), x, y);
    return 0;
}
