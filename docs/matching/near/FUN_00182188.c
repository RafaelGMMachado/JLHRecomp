typedef unsigned long u64;
struct E { short delta; short index; void (*fn)(void *, int); };
struct Obj { struct E *vt; };
struct Node { int a, b, c; struct Obj *obj; };
struct It { int a; struct Node *cur; int c[6]; };
extern u64 D_003F7D88;
extern char D_003FAF50[8];
asm(".extern D_003F7D88, 8");
extern void FUN_00174ce0(struct It *, void *, u64);
extern void FUN_00174dc8(struct It *);
extern void FUN_00174d78(struct It *, int);

void FUN_00182188(void)
{
    struct It it;

    FUN_00174ce0(&it, D_003FAF50, D_003F7D88);
    {
        struct Node *n;
        for (n = it.cur; n; n = it.cur) {
            struct Obj *o;
            if ((o = n->obj) != 0)
                o->vt[21].fn((char *)o + o->vt[21].delta, 3);
            FUN_00174dc8(&it);
        }
    }
    FUN_00174d78(&it, 2);
}
