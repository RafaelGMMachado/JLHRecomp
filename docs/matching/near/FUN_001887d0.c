extern char D_003B6EB0[];
extern char D_003F7DE0[];
extern int FUN_001889d8(void *, void *, int);
extern void FUN_00183f70(void *, int);
extern void FUN_00174b78(void *);
extern void FUN_0017b3b0(void *);

/* Hypothesis: g++ 2.95 deleting destructor shape: releases the entries of the table, then three sub-objects. */
void FUN_001887d0(char *self, int flags)
{
    int i;
    *(char **)self = D_003B6EB0;
    i = 0;
    while (FUN_001889d8(self, D_003F7DE0, i) != 0) {
        int t = i;
        i++;
        FUN_00183f70(self, FUN_001889d8(self, D_003F7DE0, t));
    }
    FUN_00174b78(self + 0x28);
    FUN_00174b78(self + 0x24);
    FUN_00174b78(self + 0x20);
    if (flags & 1)
        FUN_0017b3b0(self);
}
