extern void FUN_001abe00(int, int);
void FUN_001111e0(unsigned char *o, int v)
{
    int i;
    *o |= 0x80;
    if (v < 0) v = 0;
    if (v > 5) v = 5;
    for (i = 0; i < 15; i++) {
        FUN_001abe00(i, v);
    }
}
