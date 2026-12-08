/* Inserts b after a. */
struct N { struct N *next; struct N *prev; };

void FUN_00174928(struct N *a, struct N *b)
{
    b->next = a->next;
    if (a->next)
        a->next->prev = b;
    b->prev = a;
    a->next = b;
}
