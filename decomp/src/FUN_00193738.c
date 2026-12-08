struct N { int v; struct N *next; };
struct O { char pad[0x34]; struct N *head; };
extern char D_006678D8[];
extern void FUN_0017cc70(void *, void *);

int FUN_00193738(struct O *o)
{
    struct N *n = o->head;
    int v = n->v;
    o->head = n->next;
    FUN_0017cc70(D_006678D8, n);
    return v;
}
