/* g++ 2.95 virtual call: the vtable entry is { short delta; short index; fn }
   and the call adjusts `this` by delta.  The two identical branches are a
   permuter find: they change only the register allocation, and cc1 then
   keeps `o` in $v1 and the vtable/fn in $v0, as the game does.  The branch
   itself is folded away (no test on o->vt is emitted). */
struct VEnt { short delta; short index; int (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; };

int FUN_00139980(void *arg, struct Obj *o)
{
    if (o->vt)
        return o->vt[10].fn((char *)o + o->vt[10].delta, arg);
    else
        return o->vt[10].fn((char *)o + o->vt[10].delta, arg);
}
