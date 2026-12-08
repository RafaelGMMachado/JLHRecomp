/* Contrast: the plain virtual call.  Same 12 instructions and the same
   schedule, but cc1 keeps `o` in $a2 and the vtable/fn in $v1 where the game
   uses $v1/$v0: 5 words differ. */
struct VEnt { short delta; short index; int (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; };

int FUN_00139980(void *arg, struct Obj *o)
{
    return o->vt[10].fn((char *)o + o->vt[10].delta, arg);
}
