extern char D_003F8088[];
extern int FUN_001a8080(char *, char *, int, char *);
extern int FUN_001a84e8(char *, char *);

int FUN_001a9220(char *self, int a1)
{
    int r;
    char *p = self + 0x100;
    if (FUN_001a8080(self, D_003F8088, a1, p))
        r = FUN_001a84e8(self, p);
    else
        r = 0;
    return r;
}
