void FUN_001486b0(unsigned short *d, unsigned short *s)
{
    while (*d)
        d++;
    while (*s)
        *d++ = *s++;
    *d = 0;
}
