struct Node { char pad[8]; int f8; };
extern void FUN_0017c1f8(char *, struct Node *);

int FUN_0017bb98(char *o, char *p)
{
    struct Node *n = (struct Node *)(p - *(int *)(o + 0x24));
    FUN_0017c1f8(o, n);
    return n->f8;
}
