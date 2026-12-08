extern char D_003F7D52;
extern int D_003FAD64;
extern void FUN_00181698(int, char *, int);

void FUN_00169bc0(char a, char b, int c)
{
    char buf[0x190];
    char *p;

    if (D_003F7D52) {
        p = buf;
        *p++ = 2;
        *p++ = a;
        *p++ = b;
        *p++ = c;
        FUN_00181698(D_003FAD64, buf, p - buf);
    }
}
