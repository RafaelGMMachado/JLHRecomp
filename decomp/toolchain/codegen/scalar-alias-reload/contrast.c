struct N { struct N *next; struct N **pprev; };
struct B { int a, b; struct N *node; };
struct O { char pad[0x28]; struct B *f28; };
extern struct N *D_003FAF60;

void FUN_00182690(struct O *o)
{
    if (o->f28) {
        struct N *n = o->f28->node;
        *n->pprev = n->next;
        if (n->next)
            n->next->pprev = n->pprev;
        n->pprev = &D_003FAF60;
        n->next = D_003FAF60;
        D_003FAF60 = n;
        if (n->next)
            n->next->pprev = &n->next;
    }
}
