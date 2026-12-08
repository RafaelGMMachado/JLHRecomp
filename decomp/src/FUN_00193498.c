/* Hypothesis: find a node whose +0x10 equals key in a linked list (next at +0x1c). */
struct N { char pad[0x10]; int key; char pad1[8]; struct N *next; };

struct N *FUN_00193498(void *unused, struct N *n, int key)
{
    while (n) {
        if (n->key == key)
            return n;
        n = n->next;
    }
    return 0;
}
