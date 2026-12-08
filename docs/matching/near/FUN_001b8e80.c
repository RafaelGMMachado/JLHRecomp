struct M { int pad[2]; int x; };
struct L { struct M *m; };
struct N { char pad[0x1290]; int a; int t; struct N *prev; struct N *next; struct L *link; };
extern struct N *D_003FB170;
extern struct N * volatile D_003FB16C;
extern volatile int D_003F736C;

struct N *FUN_001b8e80(int a, struct L *l)
{
    struct N *n = D_003FB170;
    struct N *m = n->next;
    struct N *r;

    do {
    D_003FB170 = m;
    m->prev = 0;
    if (n->link)
        n->link->m->x = 0;
    n->link = l;
    } while (0);
    do {
        r = n;
    } while (0);
    *(struct N * volatile *)&n->prev = D_003FB16C;
    D_003FB16C->next = n;
    D_003FB16C = n;
    *(struct N * volatile *)&n->next = 0;
    {
        int t = D_003F736C;
        n->a = a;
        n->t = t;
    }
    return r;
}
