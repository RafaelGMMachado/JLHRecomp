/* Two chained g++ virtual calls (hypothesis). */
struct VEntry { short delta; short index; void *(*fn)(void *, ...); };
struct Obj { struct VEntry *vt; };
struct Self { char pad[4]; int ref; char pad2[0x24]; int value; };
extern struct Obj *FUN_0025a298(void *);

void FUN_0011ef70(struct Self *self)
{
    struct Obj *o = FUN_0025a298(&self->ref);
    {
        struct Obj *p = o->vt[39].fn((char *)o + o->vt[39].delta);
        p->vt[13].fn((char *)p + p->vt[13].delta, self->value);
    }
}
