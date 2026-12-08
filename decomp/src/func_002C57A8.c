struct S { char pad0[0x4E8]; int a; int b; int c; int d; };
int func_002C57A8(struct S *o, int x) { if (x == o->b || x == o->c) return 1; if (x == o->d) return 1; return x == o->a; }
