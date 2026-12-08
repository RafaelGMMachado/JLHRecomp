extern int FUN_00323480(int, int *);
extern void FUN_00380ec0(int, char *);
extern char D_003D2C98[];
struct O { int x; int h; };

int FUN_0019dde0(struct O *o)
{
    int v;

    if (o->h == 0) {
        FUN_00380ec0(0x1000, D_003D2C98);
        return 0;
    }
    if (FUN_00323480(o->h, &v) != 0)
        return 0;
    return v;
}
