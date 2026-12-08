extern void FUN_002e5860(void *);
extern void FUN_002caaf0(void *, int);
struct S { char pad0[1160]; int a; char pad1[4]; int b; };
void FUN_002e3008(struct S *o) { FUN_002e5860(o); o->b = 0; o->a = 2; FUN_002caaf0(o, 3); }
