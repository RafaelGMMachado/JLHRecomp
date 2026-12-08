struct VEnt { short delta; short index; void *(*fn)(); };
struct Obj { struct VEnt *vt; };
void FUN_002a4608(struct Obj *o)
{
    struct Obj *p = (struct Obj *)o->vt[41].fn((char *)o + o->vt[41].delta);
    p->vt[11].fn((char *)p + p->vt[11].delta);
}
