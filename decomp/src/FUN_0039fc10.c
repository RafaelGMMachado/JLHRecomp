/* Deleting destructor shape with the vtable at +0x2C. */
struct O { char pad[0x2C]; void *vt; };
extern char D_003C7BA0[];
extern void FUN_0017c7e8();

void FUN_0039fc10(struct O *o, int f)
{
    o->vt = D_003C7BA0;
    if (f & 1)
        FUN_0017c7e8();
}
