/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B33C0[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);
struct VEnt { short delta; short index; void (*fn)(); };

void FUN_00135190(char *self, int flags)
{
    char *o;

    *(char **)(self + 8) = D_003B33C0;
    o = *(char **)(self + 0x10);
    if (o) {
        struct VEnt *vt = *(struct VEnt **)(o + 0x30);
        vt[1].fn(o + vt[1].delta, 3);
    }
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
