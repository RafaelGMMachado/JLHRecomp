extern int FUN_00323890(int, int *);
extern void FUN_00380ec0(int, char *);
extern char D_003D2D88[];
struct O { int x; int h; };

int FUN_0019e0d0(struct O *o)
{
    int v;

    if (o->h == 0) {
        FUN_00380ec0(0x1000, D_003D2D88);
        return 0;
    }
    if (FUN_00323890(o->h, &v) != 0)
        return 0;
    return v;
}
