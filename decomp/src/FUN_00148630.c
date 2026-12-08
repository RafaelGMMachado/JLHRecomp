/* Wide string to narrow string (low byte of each character). */
void FUN_00148630(char *d, unsigned short *s)
{
    while (*s) {
        *d = *s;
        s++;
        d++;
    }
    *d = 0;
}
