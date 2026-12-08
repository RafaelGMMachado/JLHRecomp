struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern void FUN_00119268(int, int, int, int);
int FUN_00100a78(void *state, struct Args *args)
{
    char buf[0x110];
    FUN_0019d198(buf, state, args->a1);
    FUN_00119268(FUN_0019d248(buf), 1, 0, 0x800);
    return 0;
}
