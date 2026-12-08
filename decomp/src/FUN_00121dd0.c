/* g++ 2.95 virtual call: the vtable entry is { short delta; short index; fn }
   and the call adjusts `this` by delta.  The two identical branches are a
   permuter find: they give the game's register allocation ($v1/$v0). */
struct VEnt { short delta; short index; int (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; };

int FUN_00121dd0(void *arg, struct Obj *o)
{
    if (o->vt)
        return o->vt[14].fn((char *)o + o->vt[14].delta, arg);
    else
        return o->vt[14].fn((char *)o + o->vt[14].delta, arg);
}
