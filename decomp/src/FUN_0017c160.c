struct Node { char pad[0xC]; struct Node *fC; struct Node *f10; };
extern void FUN_0017c138(int, struct Node *, struct Node **, int *);

void FUN_0017c160(int a, struct Node *n, struct Node *at, struct Node **head, int *cnt)
{
    if (at) {
        struct Node *nx = at->fC;
        n->fC = nx;
        if (nx)
            nx->f10 = n;
        n->f10 = at;
        at->fC = n;
    } else {
        FUN_0017c138(a, n, head, cnt);
    }
}
