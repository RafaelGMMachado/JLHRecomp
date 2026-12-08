extern int FUN_002cb490(void *);
extern void FUN_002f3ae8(void *);
struct S { char pad0[1220]; int a; };
void FUN_002f42a0(struct S *o) { if (FUN_002cb490(o)) { o->a = 0; FUN_002f3ae8(o); } }
