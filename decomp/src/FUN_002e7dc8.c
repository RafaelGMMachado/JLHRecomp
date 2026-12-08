extern void FUN_002cb4d0(void *);
struct S { char pad0[1196]; int a; int b; char pad1[8]; int c; };
void FUN_002e7dc8(struct S *o) { o->c = 0; o->b = o->a; o->a = 2; FUN_002cb4d0(o); }
