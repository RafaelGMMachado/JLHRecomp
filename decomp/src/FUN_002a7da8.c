extern void FUN_002a8330(void *, int);
int FUN_002a7da8(void *o, int *buf)
{
    int *start = buf;
    buf++;
    FUN_002a8330(o, buf[-1]);
    return (char *)buf - (char *)start;
}
