struct S { char pad0[1204]; int a; char pad1[4]; int b; };
int FUN_002c58a8(struct S *o, int v) { o->a = v; o->b = 0; return 1; }
