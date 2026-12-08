typedef struct { short delta; short index; int (*fn)(); } Vt;
typedef struct { Vt *vt; } Obj;
extern Obj *FUN_0025a298(char *);

void FUN_001ee850(char *a)
{
    Obj *o = FUN_0025a298(a + 4);
    Obj *r = (Obj *)o->vt[39].fn((char *)o + o->vt[39].delta);
    r->vt[11].fn((char *)r + r->vt[11].delta, 0x64323232);
}
