extern int D_003F7AE0;
extern void *FUN_001712d8(int, const char *);
extern char D_003C8278[];
extern char D_003C82A8[];
extern void FUN_00380ec0(int, const char *);
struct Cmd { unsigned int n; int a1; int a2; };
extern char D_003C8498[];
extern void FUN_0016fe88(void *, int);
int FUN_00103c00(void *state, struct Cmd *c)
{
    void *o;
    int flag;
    if ((c->n >> 2) != 1) {
        FUN_00380ec0(4, D_003C8498);
        return -1;
    }
    flag = c->a1 != 0;
    o = FUN_001712d8(D_003F7AE0, D_003C82A8);
    if (!o) {
        return -1;
    }
    FUN_0016fe88(o, flag);
    return 0;
}
