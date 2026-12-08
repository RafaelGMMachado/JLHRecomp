asm(".extern D_003F9940, 1");
extern char D_003F9940;
extern char D_003F9941;
int func_002A6BB8(void *o, char *buf)
{
    char *start = buf;
    int c;
    buf++;
    c = buf[-1];
    buf++;
    D_003F9940 = c;
    c = buf[-1];
    D_003F9941 = c;
    return buf - start;
}
