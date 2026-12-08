int FUN_0015e718(int *o)
{
    int x = o[1];
    x = o[2] + (x << 6) + (x << 16) - x;
    return o[3] + (x << 6) + (x << 16) - x;
}
