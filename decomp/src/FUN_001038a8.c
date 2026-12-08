extern int D_003F7AE0;
extern void *FUN_001712d8(int, const char *);
extern char D_003C8278[];
extern char D_003C82A8[];
extern void FUN_00380ec0(int, const char *);
struct Cmd { unsigned int n; int a1; int a2; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d248(void *);
extern void FUN_0016c778(void *, int);
int FUN_001038a8(void *state, struct Cmd *c)
{
    char buf[0x110];
    void *o = FUN_001712d8(D_003F7AE0, D_003C8278);
    if (o) {
        FUN_0019d198(buf, state, c->a1);
        FUN_0016c778(o, FUN_0019d248(buf));
        return 1;
    }
    return 0;
}
