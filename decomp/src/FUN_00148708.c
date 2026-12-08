void FUN_00148708(unsigned short *d, char *s)
{
    while (*d)
        d++;
    while (*s)
        *d++ = *(unsigned char *)s++;
    *d = 0;
}
