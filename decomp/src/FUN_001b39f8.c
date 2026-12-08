extern char D_003F84D8[], D_003F84E0[], D_003F84E8[];
extern int FUN_001889d8(void *, char *, int);
extern int FUN_00188b10(void *, char *, int);
extern void FUN_00185250(void *, int);
extern void FUN_00182110(void *);

void FUN_001b39f8(void *o)
{
    if (FUN_001889d8(o, D_003F84D8, 0)) {
        FUN_00185250(o, !FUN_00188b10(o, D_003F84E0, 0));
        if (FUN_00188b10(o, D_003F84E8, 0))
            FUN_00182110(o);
    }
}
