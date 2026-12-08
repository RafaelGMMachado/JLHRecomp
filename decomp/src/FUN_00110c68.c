void FUN_00110c68(unsigned char *p, int on)
{
    if (on)
        *p |= 0x1;
    else
        *p &= ~0x1;
}
