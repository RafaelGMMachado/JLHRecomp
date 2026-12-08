/* Allocates 0x74 bytes, constructs and stores the object. */
extern void *FUN_0017b478(int, char *);
extern int FUN_0015dca0(void *);
extern char D_003CD378[];
extern int D_003F7540;
asm(".extern D_003F7540, 4");

void FUN_0015e4c0(void)
{
    D_003F7540 = FUN_0015dca0(FUN_0017b478(0x74, D_003CD378));
}
