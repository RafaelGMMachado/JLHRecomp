/* Wide-string copy. */
void FUN_001485d0(unsigned short *d, unsigned short *s)
{
    while (*s) {
        *d = *s;
        s++;
        d++;
    }
    *d = 0;
}
