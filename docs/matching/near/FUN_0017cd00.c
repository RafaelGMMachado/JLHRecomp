struct N { struct N *next; unsigned int base; };
struct O { struct N *head; int f4; int a; int b; };

int FUN_0017cd00(struct O *o, unsigned int p)
{
    int size = o->b * o->a;
    struct N *n;

    for (n = o->head; n; n = n->next) {
        if (p >= n->base && p < n->base + size)
            return 1;
    }
    return 0;
}
