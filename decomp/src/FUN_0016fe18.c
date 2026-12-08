#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Destructor: own vtable, then the base destructor. */
extern char D_003B62A8[];
extern void FUN_0016b7a0(char *, int);

void FUN_0016fe18(char *o, int flags)
{
    FLD(void *, o, 0x64C) = D_003B62A8;
    FUN_0016b7a0(o, flags);
}
