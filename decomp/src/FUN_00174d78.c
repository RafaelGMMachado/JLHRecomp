struct node { struct node *next; struct node *prev; };
extern void FUN_0017c7e8(void *);

void FUN_00174d78(struct node *n, int flags)
{
    if (n->next)
        n->next->prev = n->prev;
    if (n->prev)
        n->prev->next = n->next;
    if (flags & 1)
        FUN_0017c7e8(n);
}
