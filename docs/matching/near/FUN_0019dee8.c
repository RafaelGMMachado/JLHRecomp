extern int FUN_003237b0(int, int, int *);
extern int FUN_00325d18(int, int, int **);
struct O { int x; int h; };

int FUN_0019dee8(struct O *o, int a1, int *out)
{
    int v;
    int *p;

    if (o->h != 0) {
        if (FUN_003237b0(o->h, a1, &v) != 0)
            return 0;
        p = 0;
        if (FUN_00325d18(o->h, v, &p) != 0)
            return 0;
        *out = *p;
        return 1;
    }
    return 0;
}
