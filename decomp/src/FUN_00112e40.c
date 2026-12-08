struct V3 { int x, y, z; };
struct O { char p0[0x360]; struct V3 a, b, c, d; };
void FUN_00112e40(struct O *o, struct V3 *a, struct V3 *b, struct V3 *c, struct V3 *d)
{
    o->b = *b;
    o->c = *c;
    o->a = *a;
    o->d = *d;
}
