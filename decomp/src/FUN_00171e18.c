#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Constructor: base, then the vtable at 0x214; returns this. */
extern char D_003B66C0[];
extern void FUN_00386bd8(void *);

void *FUN_00171e18(char *o)
{
    FUN_00386bd8(o);
    FLD(void *, o, 0x214) = D_003B66C0;
    return o;
}
