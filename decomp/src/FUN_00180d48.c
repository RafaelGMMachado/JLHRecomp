struct E { int a; int b; int c; int d; };
struct O { char p[0x60]; unsigned short n; };
int FUN_00180d48(struct O *o) { if (o == 0) return 0; if (o->n == 0) return 0; return *(int *)((char *)o + (o->n << 4) + 4); }
