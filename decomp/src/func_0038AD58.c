struct Obj { char pad[0x370]; int v; };

int func_0038AD58(struct Obj *o, int b)
{
    if (!b)
        return o->v != 0;
    return 1;
}
