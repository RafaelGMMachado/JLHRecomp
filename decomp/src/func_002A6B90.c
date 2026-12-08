asm(".extern D_003F9940, 1");
extern unsigned char D_003F9940;
extern unsigned char D_003F9941;
int func_002A6B90(void *o, char *buf)
{
    char *start = buf;
    *buf++ = D_003F9940;
    *buf++ = D_003F9941;
    return buf - start;
}
