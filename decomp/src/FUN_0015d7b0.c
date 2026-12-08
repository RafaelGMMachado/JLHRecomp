struct S { int a, pad, b, c; };
extern struct S *FUN_0015c9f8(int);
extern char D_003CCC18[];
extern void FUN_00380ec0(int, char *, ...);

int FUN_0015d7b0(int key, int *name)
{
    struct S *s = FUN_0015c9f8(key);
    int r;
    if (s) {
        r = s->b;
    } else {
        FUN_00380ec0(0x800, D_003CCC18, *name);
        r = -1;
    }
    return r;
}
