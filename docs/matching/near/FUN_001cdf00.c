extern void FUN_001ca228(int, float);
struct V { char p[0x1B4]; int f1b4; };
struct O { struct V *v; char p[0xC]; int f10; };
int FUN_001cdf00(struct O *o)
{
    FUN_001ca228((int)o->v, 0.0f);
    o->f10 = o->v->f1b4;
    return 0;
}
