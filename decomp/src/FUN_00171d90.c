struct vent { short delta; short index; int (*fn)(void *); };
extern int D_003FAD9C;
extern int D_003FAD98;
extern void func_00171D88(void);
extern void FUN_00376be0(void (*)(void));
extern char *FUN_00380ef8(int *);
extern int FUN_0019d8e0(void);
extern int FUN_0019db60(int, char *);
extern char D_003D0148[];
asm(".extern D_003FAD9C, 4");
asm(".extern D_003FAD98, 4");

int *FUN_00171d90(void)
{
    char *p;

    if (D_003FAD9C == 0) {
        D_003FAD9C = 1;
        D_003FAD98 = 0;
        FUN_00376be0(func_00171D88);
    }
    p = FUN_00380ef8(&D_003FAD98);
    if ((*(struct vent **)p)[7].fn(p + (*(struct vent **)p)[7].delta) == 0)
        D_003FAD98 = FUN_0019db60(FUN_0019d8e0(), D_003D0148);
    return &D_003FAD98;
}
