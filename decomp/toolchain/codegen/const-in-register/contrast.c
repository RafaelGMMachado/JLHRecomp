/* Contrast: the literal in the comparison becomes slti/bnez and the store
   is not a branch-likely delay slot. */
void FUN_0016b408(short *p)
{
    if (*p > 15)
        *p = 15;
}
