struct P { char pad[0xc]; int wc; };
struct O { char pad[4]; struct P *p; char pad2[0xc]; int w14; };
int FUN_002ba7a0(struct O *o)
{
    int r = 0;
    if (!o->w14) {
        int t = 0;
        if (o->p) t = o->p->wc != 0;
        if (!t) goto done;
    }
    r = 1;
done:
    return r;
}
