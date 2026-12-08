/* Contrast: declaring the symbols with an early .extern turns every access
   into a one-word %gp_rel access (the game has lui/%lo outside the slot). */
extern char D_003FAFE2;
extern char D_003FAFE3;
asm(".extern D_003FAFE2, 1");
asm(".extern D_003FAFE3, 1");

void FUN_0019b7f0(int a)
{
    if (D_003FAFE2 != a) {
        D_003FAFE3 = D_003FAFE2;
        D_003FAFE2 = a;
    }
}
