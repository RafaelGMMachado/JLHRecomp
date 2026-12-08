typedef struct H { char buf[0x400]; short id; short pad; unsigned char b[12]; } H;
extern H D_00657480[64];
void FUN_0018e298(int h) { if (h != 0) { H *base = D_00657480; int i = h & 0xFF; int new_var = i; if (D_00657480[new_var].id == h) (base + new_var)->id = 0; } }
