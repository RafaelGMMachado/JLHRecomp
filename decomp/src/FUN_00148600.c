void FUN_00148600(short *dst, const char *src)
{
    while (*src) {
        *dst++ = (unsigned char)*src++;
    }
    *dst = 0;
}
