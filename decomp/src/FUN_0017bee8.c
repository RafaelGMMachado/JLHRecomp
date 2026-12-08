struct N { int a; unsigned int size; unsigned int key; struct N *next; };
struct L { struct N *head; };

struct N *FUN_0017bee8(struct L *l, unsigned int key)
{
    struct N *n = l->head;
    struct N *best = 0;

    if (n) {
    again:
        if (n->key >= key) {
            if (!best)
                best = n;
            else if (best->size < n->size)
                best = n;
        }
        n = n->next;
        if (n)
            goto again;
    }
    return best;
}
