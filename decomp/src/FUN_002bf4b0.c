extern long FUN_0017d9b0(int, int);
struct S { char pad0[8]; long a; int b; char pad1[4]; int c; };
void FUN_002bf4b0(struct S *o, int v) { if (o->b) { o->c = v; o->a = FUN_0017d9b0(o->b, v); } }
