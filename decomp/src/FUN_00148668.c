/* Wide-string copy of at most n characters, always terminated. */
void FUN_00148668(unsigned short *d, unsigned short *s, int n)
{
    int i = 0;
    while (*s && i < n) {
        *d = *s;
        s++;
        d++;
        i++;
    }
    *d = 0;
}
