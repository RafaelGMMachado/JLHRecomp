struct VE { short delta; short idx; void (*fn)(char *); };
struct O { struct VE *vt; };
extern char D_006C7400[];
extern struct O *FUN_00279030(void *);

void FUN_00394eb8(void)
{
    struct O *o = FUN_00279030(D_006C7400);
    o->vt[13].fn((char *)o + o->vt[13].delta);
}
