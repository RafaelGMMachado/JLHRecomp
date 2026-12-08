struct Node { char pad[8]; unsigned f8; struct Node *fC; };

unsigned FUN_0017be58(struct Node **h)
{
    struct Node *n = *h;
    unsigned m = 0;
    if (n) {
        do {
            unsigned v = n->f8;
            n = n->fC;
            if (m < v)
                m = v;
        } while (n);
    }
    return m;
}
