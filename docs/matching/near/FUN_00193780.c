struct N { char pad[0x1C]; struct N *next; };
struct L { char pad[0x24]; struct N *head; };
extern char D_00667880[];
extern void FUN_0017cc70(void *, void *);

void FUN_00193780(struct L *l)
{
    struct N *t = l->head;
    struct N *n = t;
    if (t) {
again:
        do { } while (0);
        t = n;
        n = n->next;
        FUN_0017cc70(D_00667880, t);
        if (n)
            goto again;
        l->head = 0;
    }
}
