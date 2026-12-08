void FUN_0033f940(unsigned long a, unsigned char *b, unsigned char *c, unsigned char *d, unsigned char *e)
{
    *b = (a >> 24) & 0xFF;
    *c = (a >> 16) & 0xFF;
    *d = (a & 0xFF00) >> 8;
    *e = a & 0xFF;
}
