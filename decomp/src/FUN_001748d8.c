extern void **D_003FADE4;
void *FUN_001748d8(void)
{
    void **p = D_003FADE4;
    if (p == 0)
        return 0;
    D_003FADE4 = *p;
    return p;
}
