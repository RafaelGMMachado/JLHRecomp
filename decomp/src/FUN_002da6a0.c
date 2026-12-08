extern void FUN_002cb100(void *, char *);
extern void FUN_002cb4d0(void *);
extern char D_003E7880[];
struct S { char pad0[1160]; int a; char pad1[4]; int b; };
void FUN_002da6a0(struct S *o) { o->b = 0; o->a = 3; FUN_002cb100(o, D_003E7880); FUN_002cb4d0(o); }
