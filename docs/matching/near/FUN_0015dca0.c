extern char D_003B5F38[];
extern char D_003CCE68[];
extern void FUN_0015e478(void *);
extern void FUN_003857a8(void *);
extern void FUN_00385a78(void *, int, char *);
extern void FUN_00385c10(void *);

char *FUN_0015dca0(char *self)
{
    FUN_0015e478(self);
    *(char **)self = D_003B5F38;
    FUN_003857a8(self + 4);
    FUN_00385a78(self + 0x18, 0x2CEC, D_003CCE68);
    *(int *)(self + 0x58) = 0;
    *(int *)(self + 0x54) = -1;
    FUN_00385c10(self + 0x5C);
    *(int *)(self + 0x70) = 0;
    return self;
}
