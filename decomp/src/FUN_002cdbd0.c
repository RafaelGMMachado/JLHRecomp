struct S { char pad0[1292]; int a; int b; char pad1[4]; int c; };
void FUN_002cdbd0(struct S *o, int v) { o->a = v; o->c = 0; if (o->b >= 4 && v == 1) o->a = 2; }
