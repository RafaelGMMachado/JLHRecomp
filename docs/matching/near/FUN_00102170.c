struct Args { int a0; int a1; int a2; int a3; int a4; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern char D_003F7F39;
extern char D_00575A18[];
extern int FUN_001020a8(void);
extern void FUN_00164e10(int);
extern void FUN_003750c0(void *, int);
int FUN_00102170(void *state, struct Args *args)
{
    char buf[0x110];
    FUN_0019d198(buf, state, args->a1);
    if (D_003F7F39 || !FUN_001020a8()) {
        FUN_00164e10(0);
        FUN_003750c0(D_00575A18, FUN_0019d248(buf));
    }
    return 0;
}
