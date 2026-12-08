/* Contrast: the same loop written with `for`.  cc1's loop optimizer runs on
   it: the count is reversed into a down-counter, the element address is
   strength-reduced (+0xB8 per pass, no mult) and the symbol address is hoisted
   out of the loop - 14 words instead of the game's 15. */
struct Entry { char pad[0x44]; int f44; char pad2[0xB8 - 0x48]; };
extern struct Entry D_006C2D60[];
extern int D_003F85F8;

int FUN_00100ef8(void)
{
    int i;

    for (i = 0; i < D_003F85F8; i++)
        D_006C2D60[i].f44 = 0;
    return 0;
}
