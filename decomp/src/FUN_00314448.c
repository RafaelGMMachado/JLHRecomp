extern void FUN_002cae10(void *, char *);
extern char D_003EB520[];
struct S { char pad0[1196]; int a; int b; char pad1[4]; int c; };
void FUN_00314448(struct S *o) { o->a = o->b; o->b = 12; o->c = 0; FUN_002cae10(o, D_003EB520); }
