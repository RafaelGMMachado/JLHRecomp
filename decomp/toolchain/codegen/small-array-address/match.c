/* Address getter. With a known size (<= 8 bytes) the cc1 uses the `la` macro, which expands to
   two words, so the delay slot of `jr` stays a nop (16 bytes, as in the game). */
extern char D_003FBA38[8];

char *func_00278528(void)
{
    return D_003FBA38;
}
