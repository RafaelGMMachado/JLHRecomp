/* g++ 2.95 virtual call: the vtable entry is { short delta; short index; fn }
   and the call adjusts `this` by delta. */
struct VEnt { short delta; short index; int (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; };

int FUN_00139980(void *arg, struct Obj *o)
{
    return o->vt[10].fn((char *)o + o->vt[10].delta, arg);
}
