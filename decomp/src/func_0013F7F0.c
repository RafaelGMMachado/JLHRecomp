/* Copies the flag word at +0xC and returns 0. */
struct Obj { char pad[0xC]; int flags; };

int func_0013F7F0(struct Obj *a, struct Obj *b)
{
    a->flags = b->flags;
    return 0;
}
