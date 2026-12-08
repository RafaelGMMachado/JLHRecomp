struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern int FUN_001aea70(int);
extern void FUN_00167ef8(int, int, int, int);
int FUN_00101880(void *state, struct Args *args)
{
    char buf[0x110];
    FUN_0019d198(buf, state, args->a1);
    FUN_00167ef8(FUN_001aea70(FUN_0019d248(buf)), 0xB4, -1, 0);
    return 0;
}
