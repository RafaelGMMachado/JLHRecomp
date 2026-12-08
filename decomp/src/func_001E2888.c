int func_001E2888(int *a, int *b)
{
    int x = *a;
    int y = *b;
    if (x < y)
        return 1;
    if (x > y)
        return -1;
    return 0;
}
