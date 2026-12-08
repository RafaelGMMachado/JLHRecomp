/* Lazily creates the manager. */
extern void *D_003F7AE0;
extern void *FUN_0017c778(int);
extern void *FUN_00170558(void *);
asm(".extern D_003F7AE0, 4");

void FUN_00170528(void)
{
    if (D_003F7AE0 == 0)
        D_003F7AE0 = FUN_00170558(FUN_0017c778(0x28));
}
