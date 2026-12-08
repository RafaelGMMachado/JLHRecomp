void FUN_00110d88(unsigned char *p, int on)
{
    if (on)
        *p |= 0x40;
    else
        *p &= ~0x40;
}
