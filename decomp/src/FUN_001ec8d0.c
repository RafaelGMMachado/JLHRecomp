struct O { char p[0x38C]; float f38C; };

void FUN_001ec8d0(struct O *o, float x)
{
    if (x < 1.0f)
        x = x * 100.0f;
    o->f38C = x;
}
