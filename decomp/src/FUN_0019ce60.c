extern int FUN_0019c6d8(void);
extern void FUN_00380ec0(int, char *, int);
extern void FUN_0019d000(void *);
extern char D_003D29F0[];

void *FUN_0019ce60(void *self, int a1, int a2)
{
    if (FUN_0019c6d8())
        FUN_00380ec0(4, D_003D29F0, a2);
    FUN_0019d000(self);
    return self;
}
