/* Clears field +0x44 of each 0xB8-byte entry.  The loop is built with goto:
   cc1's loop optimizer only sees for/while/do loops, and the game keeps the
   index, the mult and the symbol address inside the loop body. */
struct Entry { char pad[0x44]; int f44; char pad2[0xB8 - 0x48]; };
extern struct Entry D_006C2D60[];
extern int D_003F85F8;

int FUN_00100ef8(void)
{
    int n = D_003F85F8;
    int i = 0;

    if (n > 0) {
    again:
        D_006C2D60[i].f44 = 0;
        i++;
        if (i < n)
            goto again;
    }
    return 0;
}
