struct obj {
    short s0, s2; char pad4[0x40];
    float f44, f48; int x4c; char pad50[0x10];
    int x60, x64, x68, x6c, x70, x74, x78;
};

struct obj *FUN_0016a160(struct obj *o)
{
    o->s0 = 0;
    o->s2 = 0;
    o->f44 = -1.0f;
    o->f48 = -1.0f;
    o->x4c = -1;
    o->x68 = 0x80;
    o->x64 = 0x80;
    o->x6c = 0;
    o->x60 = 0;
    o->x74 = 0;
    o->x70 = 0;
    o->x78 = 0;
    return o;
}
