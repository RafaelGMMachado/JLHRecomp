#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Destructor: own vtable, then the base destructor. */
extern char D_003B66C0[];
extern void FUN_00386c58(void *, int);

void FUN_00171e50(char *o, int flags)
{
    FLD(void *, o, 0x214) = D_003B66C0;
    FUN_00386c58(o, flags);
}
