extern int FUN_001c0338(int, unsigned char);

int FUN_001c01b0(int a)
{
    int i;
    int n = 0;

    i = 0;
loop:
    if (FUN_001c0338(a, i))
        n++;
    if (++i < 4)
        goto loop;
    return n;
}
