/* Two chained g++ 2.95 virtual calls. Reading the vtable pointer into a
   reused local before each call gives the game's register allocation,
   as in FUN_0011ef70. */
struct VEntry { short delta; short index; void *(*fn)(void *, ...); };
struct Obj { struct VEntry *vt; };
extern struct Obj *FUN_0025a298(void *);

void FUN_001ee850(char *self)
{
    struct VEntry *vt;
    struct Obj *o = FUN_0025a298(self + 4);

    vt = o->vt;
    {
        struct Obj *p = o->vt[39].fn((char *)o + vt[39].delta);

        vt = p->vt;
        p->vt[11].fn((char *)p + vt[11].delta, 0x64323232);
    }
}
