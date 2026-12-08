struct VE { short d; short i; void *(*fn)(void *); };
struct VT1 { char pad[0x138]; struct VE e; };
struct VT2 { char pad[0x10]; struct VE e; };
struct Obj2 { struct VT2 *vt; };
struct Obj1 { struct VT1 *vt; };

void *FUN_003873e0(struct Obj1 *o)
{
    struct Obj2 *p = (struct Obj2 *)(o->vt->e.fn)((char *)o + o->vt->e.d);
    return (p->vt->e.fn)((char *)p + p->vt->e.d);
}
