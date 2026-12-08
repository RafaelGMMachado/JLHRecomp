struct O { char p[0x60]; float f60; float f64; int f68; char q[4]; int f70; };

void FUN_003216f8(struct O *o)
{
    if (o->f64 > o->f60) {
        o->f68 = 0;
        o->f70 = 1;
        o->f64 = 0;
    }
}
