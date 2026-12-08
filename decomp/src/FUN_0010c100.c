struct O { char p[0x80]; float f80; };
int FUN_0010c100(struct O *o)
{
    if (o->f80 > 1.0f) {
        o->f80 = 1.0f;
        return 1;
    }
    if (o->f80 < 0.0f) {
        o->f80 = 0.0f;
        return 1;
    }
    return 0;
}
