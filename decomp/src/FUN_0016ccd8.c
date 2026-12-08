int FUN_0016ccd8(char *o, int i)
{
    if (i < 0 || i >= *(int *)(o + 0xDE4))
        return 0;
    return *(int *)(o + i * 0x98 + 0xC04);
}
