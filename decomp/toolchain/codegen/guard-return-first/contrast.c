/* Contrast for guard-return-first: the range test written as the "then" block.
   cc1 lays the compute block after the branch and the return-0 block at the
   end with the opposite branch sense: 6 words differ. */
char *func_001A84C0(char *o, unsigned int i)
{
    if (i < 4)
        return o + (i * 0x82 + 0xF14);
    return 0;
}
