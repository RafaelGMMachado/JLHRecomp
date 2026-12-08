struct Ref { char p[0x14]; void *back; };
struct Slot { struct Ref *ref; char p[0x1C]; };
struct O { int x0; char count; char max; short flags; int x8; struct Slot s[1]; };
void FUN_00106570(struct O *o)
{
    int i = 0;
    if (o->max > 0) {
    again:
        if (o->s[i].ref) { o->s[i].ref->back = 0; o->s[i].ref = 0; }
        i++;
        if (i < o->max) goto again;
    }
    o->count = 0;
}
