#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Destructor: own vtable, then the base destructor. */
extern char D_003B6348[];
extern void FUN_0016b7a0(char *, int);

void FUN_0016ea28(char *o, int flags)
{
    FLD(void *, o, 0x64C) = D_003B6348;
    FUN_0016b7a0(o, flags);
}
