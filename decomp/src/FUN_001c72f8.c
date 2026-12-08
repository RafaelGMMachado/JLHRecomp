struct O { char pad[0x3F8]; int x; };
extern long FUN_00188fc8(void *);

int FUN_001c72f8(struct O *o, void *p)
{
    int ret;

    if (o->x) {
        long v = FUN_00188fc8(p);
        int r = 1;

        if (v & ((long)0x8000 << 26))
            r = 0;
        ret = r;
    } else {
        ret = 0;
    }
    return ret;
}
