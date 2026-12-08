/* Sets a flag when the strings are equal. */
extern char D_004D5B28[];
extern char D_003F7BF8[];
extern int D_003F7B2C;
extern int FUN_00374f74(const char *, const char *);
asm(".extern D_003F7B2C, 4");

void FUN_00176cf8(void)
{
    if (FUN_00374f74(D_004D5B28, D_003F7BF8) == 0)
        D_003F7B2C = 1;
}
