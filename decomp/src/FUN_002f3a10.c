extern void FUN_002f3ae8(void *);
extern void FUN_002cc230(void *, int);
struct S { char pad0[1160]; int a; char pad1[4]; int b; };
void FUN_002f3a10(struct S *o) { o->b = 0; o->a = 2; FUN_002f3ae8(o); FUN_002cc230(o, 0); }
