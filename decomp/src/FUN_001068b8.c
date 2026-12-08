struct Ref { char p[0x14]; void *back; };
struct Slot { void *def; struct Ref *ref; float f8, fC, f10, f14, f18; short x1C; short x1E; };
struct O { int x0; char count; char max; unsigned short flags; struct Slot s[1]; };
struct Slot *FUN_001068b8(struct O *o, void *def, int flags, float a, float b, float c, float d, float e)
{
    struct Slot *s;
    if (!def) return 0;
    s = &o->s[o->count];
    if (o->count >= o->max) return 0;
    o->count++;
    o->flags |= flags;
    s->def = def;
    s->f18 = e;
    s->x1E = 0;
    if (s->ref) {
        s->ref->back = 0;
        s->ref = 0;
    }
    s->x1C = flags;
    s->f8 = a;
    s->f10 = c;
    s->fC = b;
    s->f14 = d;
    return s;
}
