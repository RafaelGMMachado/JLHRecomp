extern void FUN_00174910(void *);

struct Node { struct Node *next; struct Node **prev; struct Node *sub; int xC; };

/* Hypothesis: unlinks a node and its sub node from their intrusive lists, frees both, returns the node's xC. */
int FUN_00174ae0(struct Node *n)
{
    struct Node *s;
    int r;
    struct Node **p = n->prev;
    r = n->xC;
    if (p)
        *p = n->next;
    if (n->next)
        n->next->prev = n->prev;
    s = n->sub;
    if (s) {
        if (s->prev)
            *s->prev = s->next;
        if (s->next)
            s->next->prev = s->prev;
        FUN_00174910(s);
    }
    FUN_00174910(n);
    return r;
}
