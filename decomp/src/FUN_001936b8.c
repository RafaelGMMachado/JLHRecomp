struct N { int v; struct N *next; };
struct O { char pad[0x34]; struct N *head; };
extern char D_006678D8[];
extern struct N *FUN_0017cbf8(void *);

void FUN_001936b8(struct O *o, int v)
{
    struct N *n;
    if (!o->head) {
        o->head = FUN_0017cbf8(D_006678D8);
        if (o->head) {
            o->head->v = v;
            o->head->next = 0;
        }
    } else {
        n = FUN_0017cbf8(D_006678D8);
        if (n) {
            n->v = v;
            n->next = o->head;
            o->head = n;
        }
    }
}
