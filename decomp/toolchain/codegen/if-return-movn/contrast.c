/* Contrast: the boolean written as an expression.  cc1 emits sltu $v0,$v0,1
   (13 words); the game has addiu $a0,$zero,1 + movn $a0,$zero,$v0 (15). */
struct Obj { char pad[0x58]; long f58; };
extern long FUN_00188fc8(int);

int FUN_00100520(struct Obj *o, int key)
{
    return (FUN_00188fc8(key) & o->f58) == 0;
}
