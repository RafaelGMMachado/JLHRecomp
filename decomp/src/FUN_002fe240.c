struct Node { struct Node *next; };
extern struct Node *D_003FBDA0;

int FUN_002fe240(void)
{
    struct Node *p;
    int n = 0;
    for (p = D_003FBDA0; p != 0; p = p->next)
        n++;
    return n;
}
