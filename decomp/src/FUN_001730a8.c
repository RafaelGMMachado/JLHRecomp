struct N { struct N *next; struct N *prev; };
void FUN_001730a8(struct N *n)
{
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
}
