struct N { int a, b, c; struct N *next; struct N *prev; };

void FUN_0017c1a0(int unused, struct N *n, struct N **head, int *count)
{
    --*count;
    if (n == *head)
        *head = n->next;
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
}
