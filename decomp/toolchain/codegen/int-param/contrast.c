/* Contrast: a `char` parameter makes cc1 re-extend it (sll/sra by 24)
   before the comparison. */
extern char D_003FAFE2;
extern char D_003FAFE3;

void FUN_0019b7f0(char a)
{
    if (D_003FAFE2 != a) {
        D_003FAFE3 = D_003FAFE2;
        D_003FAFE2 = a;
    }
}
