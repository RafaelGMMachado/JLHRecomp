/* Hypothesis: address of entry i (0x82 bytes each, base +0xF14) with a range check on i.
   Guard first: `if (i >= 4) return 0;` gives the game's branch sense (beqz to the tail). */
char *func_001A84C0(char *o, unsigned int i)
{
    if (i >= 4)
        return 0;
    return o + (i * 0x82 + 0xF14);
}
