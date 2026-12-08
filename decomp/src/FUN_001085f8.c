/* (int)(float) round trip; splat shows the cvt.w.s as a .word. */
struct Obj { int a0; int a4; };

int FUN_001085f8(struct Obj *o)
{
    return (int)(float)o->a4;
}
