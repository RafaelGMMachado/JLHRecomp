/* Single-precision arithmetic stays in the FPU (lui $at / mtc1 / mul.s)
   only when the literal has the `f` suffix.  The stores use %gp_rel, so the
   globals are declared with an early .extern (see gp-extern-first). */
extern float D_003F7D34;
extern float D_003F7D38;
asm(".extern D_003F7D34, 4");
asm(".extern D_003F7D38, 4");

void FUN_0017ea30(float x)
{
    x = x * 0.25f;
    D_003F7D34 = x;
    D_003F7D38 = x;
}
