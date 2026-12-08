extern void FUN_002e5860(void *);
extern void FUN_002cb4d0(void *);
struct S { char pad0[1160]; int a; char pad1[4]; int b; };
void FUN_002e29e0(struct S *o) { FUN_002e5860(o); o->a = 0; o->b = 0; FUN_002cb4d0(o); }
