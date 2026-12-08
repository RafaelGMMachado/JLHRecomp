/* Found by the permuter (decomp/toolchain/permuter/FUN_0016b408): a constant that
   is both compared and stored goes through an int variable, so cc1 loads it
   once (addiu $v1,$zero,0xF), compares register-register (slt) and puts the
   store in the bnel delay slot. */
void FUN_0016b408(short *p)
{
    int max = 15;
    if (*p > max)
        *p = max;
}
