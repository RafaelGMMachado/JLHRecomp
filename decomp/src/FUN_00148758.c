/* Wide-string length. */
int FUN_00148758(unsigned short *s)
{
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}
