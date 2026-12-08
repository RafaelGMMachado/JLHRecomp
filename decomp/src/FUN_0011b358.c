/* Base constructor (hypothesis). */
extern char D_003B5720[];
extern char D_003FAA40[4];
extern void FUN_0025a200(char *);
extern void FUN_0011b2e0(void);
extern void FUN_00174bc8(char *, char *, char *);

char *FUN_0011b358(char *self)
{
    *(int *)self = 0;
    *(int *)(self + 4) = 0;
    *(char **)(self + 8) = D_003B5720;
    FUN_0025a200(self + 4);
    FUN_0011b2e0();
    FUN_00174bc8(D_003FAA40, self, self);
    return self;
}
