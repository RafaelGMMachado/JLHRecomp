struct Owner { char p[0x610]; void *back; };
struct Def { int x0; int len; };
struct Slot { struct Def *def; char p[0x14]; float t; int x1C; };
struct O { struct Owner *owner; char count; char max; short flags; struct Slot s[1]; };
extern void FUN_00104eb8(struct Slot *);
void FUN_00106dc0(struct O *o)
{
    if (o->owner) {
        o->owner->back = 0;
        o->owner = 0;
    }
    if (o->count) { int k = o->count - 1; struct Slot *s = &o->s[k]; s->t = s->def->len; FUN_00104eb8(s); }
}
