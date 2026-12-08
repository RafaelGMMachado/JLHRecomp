extern int FUN_0017a2e0(int *);

int FUN_0017a7c0(int *p)
{
    int r;
    do {
        r = FUN_0017a2e0(p);
        if (*p)
            return 1;
    } while (r);
    return 0;
}
