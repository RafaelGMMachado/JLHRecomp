extern void FUN_002ca790(void *, int, int);
struct S { char pad0[1196]; int a; int b; char pad1[4]; int c; };
void FUN_00315480(struct S *o) { o->a = o->b; o->b = 7; o->c = 0; FUN_002ca790(o, 3, 0); }
