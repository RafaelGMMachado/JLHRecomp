/* Hypothesis: shutdown helper: release a global object and two static ones. */
asm(".extern D_003F7EB8, 4");
extern int D_003F7EB8;
extern char D_00667880[];
extern char D_006678D8[];
extern void FUN_00193d90(int);
extern void FUN_0017ce48(void *);

void FUN_00193cc0(void)
{
    FUN_00193d90(D_003F7EB8);
    FUN_0017ce48(D_00667880);
    FUN_0017ce48(D_006678D8);
}
