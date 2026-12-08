/* Byte globals in .sbss reached with lui/%lo, except the load that cc1 put
   in a branch delay slot (.set nomacro): there ps2eeas must emit a single
   instruction and uses %gp_rel.  No early .extern for these symbols. */
extern char D_003FAFE2;
extern char D_003FAFE3;

void FUN_0019b7f0(int a)
{
    if (D_003FAFE2 != a) {
        D_003FAFE3 = D_003FAFE2;
        D_003FAFE2 = a;
    }
}
