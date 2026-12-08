struct V { short delta; short index; void (*fn)(void *); };
struct O { char pad[0x378]; struct V *vt; };
extern struct O *FUN_0019f950(int);

void FUN_00161e50(void)
{
    int i = 1;
    struct O *o;
    while (FUN_0019f950(i)) {
        o = FUN_0019f950(i++);
        o->vt[2].fn((char *)o + o->vt[2].delta);
    }
}
