struct N { char pad[0x1c]; struct N *next; };
struct L { char pad[0x24]; struct N *free; struct N *used; };

struct N *FUN_00192f40(struct L *l)
{
    struct N *n = l->free;
    struct N *nx, *u;
    if (!n)
        return 0;
    nx = n->next;
    u = l->used;
    l->free = nx;
    l->used = n;
    n->next = u;
    return n;
}
