/* Creates an object (size 0x111C), wraps it and stores the result in a global. */
extern char D_003D4808[];
extern int D_003F81D0;
extern int FUN_0017b478(int, char *);
extern int FUN_001a9de8(int);

void FUN_001aa2a0(void)
{
    int r = FUN_0017b478(0x111C, D_003D4808);
    if (r)
        r = FUN_001a9de8(r);
    D_003F81D0 = r;
}
