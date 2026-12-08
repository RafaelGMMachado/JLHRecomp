extern void FUN_003750c0(char *, char *);

char *FUN_001a5ad0(char *self, char *a, char *b)
{
    *(int *)(self + 0x40) = -1;
    FUN_003750c0(self, a);
    FUN_003750c0(self + 0x20, b);
    return self;
}
