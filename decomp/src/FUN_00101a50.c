struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern void FUN_00179ee8(int, int, int);
int FUN_00101a50(void *state, struct Args *args)
{
    char buf[0x110];
    FUN_0019d198(buf, state, args->a1);
    FUN_00179ee8(FUN_0019d240(buf), args->a2, 1);
    return 0;
}
