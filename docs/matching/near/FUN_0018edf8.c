typedef struct G { char buf[0x720]; int a720; int a724; int pad; signed char c72c; char p3[3]; int id; } G;
extern G D_006048D8[40];
int FUN_0018edf8(int h) {
  G *base; int i; int new_var;
  if (h != 0) {
    base = D_006048D8; i = h & 0xFF; new_var = i;
    if (D_006048D8[new_var].id == h) goto ok;
  }
  return 0;
ok:
  { G *p = base + new_var;
    if (p->c72c == 0 || p->a720 == 0 || p->a724 == 0) return 0;
    return 1; }
}
