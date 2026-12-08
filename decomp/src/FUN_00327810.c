struct N { unsigned short key; short pad; int val; struct N *next; };
struct O { char p[0x40]; struct N *head; };

int FUN_00327810(struct O *o, int key)
{
    struct N *n = o->head;
    while (n) {
        if (n->key == key)
            return n->val;
        n = n->next;
    }
    return 0;
}
