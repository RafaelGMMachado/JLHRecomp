struct O { char pad[0x44]; void *vt; };
extern char D_003B6728[];
extern void FUN_0017cc90(struct O *);
extern void FUN_0017c7e8(struct O *);

void FUN_0017cb00(struct O *o, int flags)
{
    o->vt = D_003B6728;
    FUN_0017cc90(o);
    if (flags & 1)
        FUN_0017c7e8(o);
}
