extern int D_003F7AE0;
extern void *FUN_001712d8(int, const char *);
extern char D_003C8278[];
extern char D_003C82A8[];
extern void FUN_00380ec0(int, const char *);
struct Cmd { unsigned int n; int a1; int a2; };
extern void FUN_0016ba78(void *, float);
extern void FUN_0016ba80(void *, int);
int FUN_00103828(void *state, struct Cmd *c)
{
    void *o = FUN_001712d8(D_003F7AE0, D_003C8278);
    int v;
    if (!o) {
        return -1;
    }
    v = 2;
    if ((int)(c->n >> 2) > 0) {
        v = c->a1;
    }
    FUN_0016ba78(o, (float)v);
    FUN_0016ba80(o, 0);
    return 0;
}
