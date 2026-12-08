struct VE { short delta; short index; int (*fn)(void *); };
struct FE { short delta; short index; float (*fn)(void *); };
struct O { char *vt; };
extern void FUN_00194358(void *, int, float);

void FUN_001947d8(void *self, struct O *o)
{
    int r = ((struct VE *)o->vt)[1].fn((char *)o + ((struct VE *)o->vt)[1].delta);
    float f = ((struct FE *)o->vt)[5].fn((char *)o + ((struct FE *)o->vt)[5].delta);
    FUN_00194358(self, r, f);
}
