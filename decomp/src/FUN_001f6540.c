extern char D_003B8EA8[];
extern void FUN_0018ae58(int);
extern void FUN_001f60e8(char *, int);
typedef struct { int a, b; } Pair;

void FUN_001f6540(char *self, int flags)
{
    Pair *p = (Pair *)(self + 0x40);
    *(char **)(self + 0x30) = D_003B8EA8;
    FUN_0018ae58(p->b);
    p->a = 0;
    p->b = 0;
    FUN_001f60e8(self, flags);
}
