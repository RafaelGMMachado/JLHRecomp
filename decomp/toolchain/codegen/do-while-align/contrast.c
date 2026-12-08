/* Contrast: the same loop with goto (the goto-loop rule).  cc1 does not see a
   loop, so there is no `.p2align 3`: the alignment nop before the loop head
   is missing and the function has 13 words instead of the game's 14. */
extern int D_003F85F8;

int func_00102B78(void)
{
    int n = D_003F85F8;
    int i = 0;
    if (n > 0) {
    again:
        i++;
        if (i < n)
            goto again;
    }
    return 0;
}
