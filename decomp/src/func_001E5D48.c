/* Same shape as func_001DDC28 (see the caveat there about the unset `v`). */
struct P { char p[0x3F0]; int f; };
struct O { struct P *p; };

int func_001E5D48(struct O *o, int b)
{
    int v;
    if (b == 6) {
        v = o->p->f;
        if (v != 0)
            return 0;
    }
    if (v)
        return 1;
    else
        return 1;
}
