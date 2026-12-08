struct V3 { float x, y, z; };
extern struct V3 D_006BC8F0;
struct O { char p0[0x138]; short x138, x13A; char p13C[0xC]; float f148; char b14C, b14D; char p14E[6]; struct V3 v154; char p160[0xBE9]; unsigned char bD49; };
extern short FUN_0010a5e8(struct O *);
extern short FUN_0010a5f0(struct O *);
extern float FUN_0010a5f8(struct O *);
extern char FUN_0010a648(struct O *);
void FUN_00109bb8(struct O *o)
{
    o->x138 = FUN_0010a5e8(o);
    o->x13A = FUN_0010a5f0(o);
    { float t = D_006BC8F0.x; o->v154.x = t; t = D_006BC8F0.y; o->v154.y = t; t = D_006BC8F0.z; o->v154.z = t; }
    o->f148 = FUN_0010a5f8(o);
    o->b14D = o->bD49;
    o->b14C = FUN_0010a648(o);
}
