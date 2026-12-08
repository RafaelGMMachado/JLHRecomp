struct Obj { char pad[0x40]; unsigned long f40; };

void func_00189238(struct Obj *o, int v)
{
    o->f40 = (o->f40 & ~(3UL << 48)) | ((unsigned long)(v & 3) << 48);
}
