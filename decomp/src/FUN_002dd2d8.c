extern void FUN_002cae10(void *, char *);
extern void FUN_002cb4d0(void *);
extern char D_003E7970[];
struct S { char pad0[1160]; int a; char pad1[4]; int b; };
void FUN_002dd2d8(struct S *o) { o->b = 0; o->a = 0xC; FUN_002cb4d0(o); FUN_002cae10(o, D_003E7970); }
