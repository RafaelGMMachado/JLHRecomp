struct O { char p[0x24]; float a; float b; int c; };
void FUN_001d87e8(struct O *o, float *s)
{
    float t = s[0];
    o->a = t;
    t = s[1];
    o->c = 0;
    o->b = t;
}
