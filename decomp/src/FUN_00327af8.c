struct O { char p[0x18]; float a; float b; float c; float d; int e; };

void FUN_00327af8(struct O *o, float a, float b, float c, float d)
{
    o->a = a;
    o->c = b;
    o->b = c;
    o->d = d;
    o->e = 1;
}
