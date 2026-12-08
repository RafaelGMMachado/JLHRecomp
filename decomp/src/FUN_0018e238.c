typedef struct H { char buf[0x400]; short id; short pad; unsigned char b[12]; } H;
extern H D_00657480[64];
int FUN_0018e238(int h) {
  H *base; int i; int new_var;
  if (h != 0) {
    base = D_00657480; i = h & 0xFF; new_var = i;
    if (D_00657480[new_var].id == h) goto ok;
  }
  return 0;
ok:
  { H *p = base + new_var; int w = p->b[1]; int r = p->b[0];
    if (((w + 1) & 0x7F) == r || ((w + 2) & 0x7F) == r) return 0;
    return 1; }
}
