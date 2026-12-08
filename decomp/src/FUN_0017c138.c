struct Node { char pad[0xC]; struct Node *fC; struct Node *f10; };

void FUN_0017c138(int a, struct Node *n, struct Node **head, int *cnt)
{
    struct Node *h = *head;
    n->fC = h;
    if (h)
        h->f10 = n;
    n->f10 = 0;
    *head = n;
    *cnt = *cnt + 1;
}
