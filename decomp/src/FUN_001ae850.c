int FUN_001ae850(signed char *p, int n)
{
    int h = 0;
    int t;

    if (n > 0) {
    loop:
            h += *p++;
            t = h << 10;
            h += t;
            t = h >> 6;
            h ^= t;
            if (--n)
                goto loop;
    }
    t = h << 3;
    h += t;
    t = h >> 11;
    h ^= t;
    return h & 0x1FFF;
}
