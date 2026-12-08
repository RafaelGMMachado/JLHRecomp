extern int D_003F7AE0;
extern void *FUN_001712d8(int, const char *);
extern char D_003C8278[];
extern char D_003C82A8[];
extern void FUN_00380ec0(int, const char *);
struct Cmd { unsigned int n; int a1; int a2; };
extern char D_003C8430[];
struct T { char p[0x654]; float f654; };
int FUN_00103ae8(void *state, struct Cmd *c)
{
    struct T *o;
    if (c->n >> 2) {
        FUN_00380ec0(4, D_003C8430);
        return -1;
    }
    o = FUN_001712d8(D_003F7AE0, D_003C82A8);
    if (!o) {
        return -1;
    }
    return (int)o->f654;
}
