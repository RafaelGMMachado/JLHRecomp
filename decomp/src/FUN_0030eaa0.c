extern void FUN_0030f198(void *);
extern void FUN_0030f148(void *, int);
struct S { char pad0[12]; int a; char pad1[16]; int b; };
void FUN_0030eaa0(struct S *o) { FUN_0030f198(o); o->a = 0; o->b = 0; FUN_0030f148(o, 1); }
