void FUN_00110d68(unsigned char *p, int on)
{
    if (on)
        *p |= 0x10;
    else
        *p &= ~0x10;
}
