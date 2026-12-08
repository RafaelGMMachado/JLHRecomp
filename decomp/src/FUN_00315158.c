extern void FUN_002cae10(void *, char *);
extern char D_003EB5B8[];
struct S { char pad0[1196]; int a; int b; char pad1[4]; int c; };
void FUN_00315158(struct S *o) { o->a = o->b; o->b = 10; o->c = 0; FUN_002cae10(o, D_003EB5B8); }
