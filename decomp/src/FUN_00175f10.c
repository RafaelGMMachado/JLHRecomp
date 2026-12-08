/* Reads a little-endian 32-bit value at p + off. */
int FUN_00175f10(unsigned char *p, int off)
{
    p += off;
    return p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
}
