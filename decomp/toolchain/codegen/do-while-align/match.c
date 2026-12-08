/* Empty counting loop.  The game has a nop before the loop head so that the
   head (the slt) is 8-byte aligned: cc1 emits `.p2align 3` before every loop
   it sees as a loop (for/while/do).  A do-while inside an `if` keeps the
   counter increasing; `for`/`while` make cc1 reverse it into a down-counter. */
extern int D_003F85F8;

int func_00102B78(void)
{
    int n = D_003F85F8;
    int i = 0;
    if (n > 0) {
        do {
            i++;
        } while (i < n);
    }
    return 0;
}
