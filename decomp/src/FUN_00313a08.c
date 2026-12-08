extern void FUN_002cb4d0(void *);
struct S { char pad0[1196]; int a; int b; char pad1[4]; int c; };
void FUN_00313a08(struct S *o) { o->c = 0; o->a = o->b; o->b = 1; FUN_002cb4d0(o); }
