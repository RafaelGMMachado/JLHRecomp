struct N { struct N *next; };
struct E { short delta; short index; void (*fn)(void *, struct N *); };
struct O { struct N *head; int f4; char pad[0x10]; int f18; int f1c; int f20; char pad2[0x20]; struct E *vt; };
extern void FUN_0017cff8(struct O *);

void FUN_0017cc90(struct O *o)
{
    struct N *n;

    FUN_0017cff8(o);
    n = o->head;
    while (n) {
        struct N *cur = n;
        n = n->next;
        o->vt[3].fn((char *)o + o->vt[3].delta, cur);
    }
    o->f20 = 0;
    o->head = 0;
    o->f4 = 0;
    o->f18 = 0;
    o->f1c = 0;
}
