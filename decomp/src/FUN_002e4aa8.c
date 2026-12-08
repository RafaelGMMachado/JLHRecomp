extern void FUN_002cb4d0(void *);
struct S { char pad0[1160]; int a; char pad1[4]; int b; };
void FUN_002e4aa8(struct S *o) { FUN_002cb4d0(o); o->b = 0; o->a = 7; }
