void FUN_00322b00(unsigned char *p)
{
    unsigned char a = p[0];
    unsigned char d = p[3];
    unsigned char b = p[1];
    unsigned char c = p[2];
    p[0] = d;
    p[3] = a;
    p[1] = c;
    p[2] = b;
}
