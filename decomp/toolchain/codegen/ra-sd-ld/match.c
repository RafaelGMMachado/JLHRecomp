/* Static-initialization wrapper (same source as decomp/src/FUN_00100608.c).
   Only cc1 2.95.3-136 saves $ra with sd/ld; the other SN builds use sq/lq. */
extern void FUN_001005c0(int, int);

void FUN_00100608(void)
{
    FUN_001005c0(1, 0xFFFF);
}
