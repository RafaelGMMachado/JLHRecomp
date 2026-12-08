struct ent { int a, b, c; };
extern void FUN_00175880(int, int, int);

void FUN_00175a20(unsigned short *t)
{
    int n, i;
    struct ent *e;

    if (t) {
        n = *t;
        e = (struct ent *)(t + 2);
        i = 0;
        if (n) {
again:
            do { } while (0);
            FUN_00175880(e[i].a, e[i].b, e[i].c);
            i++;
            if (i < n)
                goto again;
        }
    }
}
