extern char D_003F78BF;
extern int FUN_0019a250(void);
extern void *FUN_0016a1b0(void);
extern void FUN_0016a580(void *);
extern void FUN_0016abf0(void *);
asm(".extern D_003F78BF, 1");

void FUN_001686d8(void)
{
    if (D_003F78BF == 0 && FUN_0019a250() == 0) {
        FUN_0016a580(FUN_0016a1b0());
        FUN_0016abf0(FUN_0016a1b0());
    }
}
