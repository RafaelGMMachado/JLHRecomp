/* A byte-sized argument compared directly against a sign-extended byte
   (beq $v0,$a0) was declared int: the caller already extended it. */
extern char D_003FAFE2;
extern char D_003FAFE3;

void FUN_0019b7f0(int a)
{
    if (D_003FAFE2 != a) {
        D_003FAFE3 = D_003FAFE2;
        D_003FAFE2 = a;
    }
}
