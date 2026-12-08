extern void FUN_003750c0(char *, char *);
extern int FUN_003751d8(char *);

void FUN_0017a110(char *d, char *s, int c)
{
    FUN_003750c0(d, s);
    d += FUN_003751d8(d) + 1;
    *d = c;
}
