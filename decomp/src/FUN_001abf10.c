struct G { unsigned char a, b, c, d; int e, f, g; };
extern struct G D_0069E3E0;
extern unsigned char D_003A5CF4[];

void FUN_001abf10(int a, int b, int c, unsigned char *p)
{
    unsigned char *s = D_003A5CF4 + a * 0x78;
    int x, y;

    s += b * 11;
    x = c * 2 + 1;
    s += x;
    x = s[0];
    y = s[1];
    D_0069E3E0.a = x;
    D_0069E3E0.b = y;
    y = p[1];
    D_0069E3E0.d = y;
    D_0069E3E0.c = p[0];
    D_0069E3E0.f = a;
    D_0069E3E0.g = b;
    D_0069E3E0.e = c;
}
