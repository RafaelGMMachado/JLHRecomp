int FUN_0031dda8(char *p, int n)
{
    int s = 0;
    if (n > 0) {
        do {
            s += *p++;
        } while (--n);
    }
    return s;
}
