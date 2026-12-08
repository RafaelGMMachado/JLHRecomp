struct Node { struct Node *next; };
extern struct Node *g_list;

int FUN_002fe240(void)
{
    struct Node *p;
    int n = 0;
    for (p = g_list; p != 0; p = p->next)
        n++;
    return n;
}
