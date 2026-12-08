typedef struct H { char buf[0x400]; short id; short pad; unsigned char b[12]; } H;
extern H D_00657480[64];
void FUN_0018df00(int h, int a, int b, int c, int d) { if (h != 0) { H *base = D_00657480; int i = h & 0xFF; int new_var = i; if (D_00657480[new_var].id == h) { (base + new_var)->b[6] = a; (base + new_var)->b[7] = b; (base + new_var)->b[8] = c; (base + new_var)->b[9] = d; } } }
