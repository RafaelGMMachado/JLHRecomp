typedef struct Node { char *str; struct Node *next; } Node;
extern void FUN_00374bec(char *p, int v, int n);
extern void FUN_003750c0(char *dst, char *src);
extern void FUN_0017c808(char *p);
extern void FUN_0017c7e8(Node *n);
extern char D_003FA820[];

char *FUN_0033f840(Node **list, char *buf)
{
    Node *n = *list;
    if (n) {
        *list = n->next;
        if (n->str) {
            FUN_00374bec(buf, 0, 0x80);
            FUN_003750c0(buf, n->str);
            if (n->str)
                FUN_0017c808(n->str);
            FUN_0017c7e8(n);
            return buf;
        }
        FUN_0017c7e8(n);
    }
    return D_003FA820;
}
