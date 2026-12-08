struct VEnt { short delta; short index; void (*fn)(); };
struct P { int w0; struct VEnt *vt; };
struct O { char pad[0x58]; struct P *p; };
void FUN_002a7de8(struct O *o)
{
    struct P *p = o->p;
    if (p) {
        struct VEnt *e = &p->vt[3];
        e->fn((char *)p + e->delta);
    }
}
