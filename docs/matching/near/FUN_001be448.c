void FUN_001be448(char *o)
{
    short *p = (short *)o;
    int i = 0;
    do {
        char *q = o + i;
        *p = -1;
        i++;
        q[0x520] = 0;
        p += 8;
    } while (i < 0x52);
}
