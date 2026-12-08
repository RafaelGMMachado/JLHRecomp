struct Owner { char p[0x610]; void *back; };
struct Ref { char p[0x14]; void *back; };
struct Slot { struct Ref *ref; char p[0x1C]; };
struct O { struct Owner *owner; char count; char max; short flags; int x8; struct Slot s[1]; };
extern void FUN_0017c7e8(void *);
void FUN_00108610(struct O *o)
{
    int i;
    if (o) {
    i = 0;
    if (o->max > 0) {
    again:
        if (o->s[i].ref) { o->s[i].ref->back = 0; o->s[i].ref = 0; }
        i++;
        if (i < o->max) goto again;
    }
    }
}
