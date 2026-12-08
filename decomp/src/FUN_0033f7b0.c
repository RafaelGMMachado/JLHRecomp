typedef struct Node { char *str; struct Node *next; } Node;
extern Node *FUN_0017c778(int n);
extern char *FUN_0017c7a0(int n);
extern void FUN_003750c0(char *dst, char *src);
extern int FUN_003751d8(char *s);

int FUN_0033f7b0(Node **list, char *s)
{
    Node *n = FUN_0017c778(8);
    char *p;
    Node *q;
    if (s && *s) {
        p = FUN_0017c7a0(FUN_003751d8(s) + 1);
        n->str = p;
        FUN_003750c0(p, s);
    } else {
        n->str = 0;
    }
    q = *list;
    *list = n;
    n->next = q;
    return 1;
}
