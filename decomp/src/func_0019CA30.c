struct O {
    char pad0[0xDC];
    unsigned char n;
    char pad1[3];
    int a[4];
    int b[4];
    int busy;
};

void func_0019CA30(struct O *o, int v)
{
    if (o->busy == 0 && o->n < 4) {
        int i;
        o->a[o->n] = v;
        i = o->n;
        o->b[i] = 0;
        i = o->n;
        o->n = i + 1;
    }
}
