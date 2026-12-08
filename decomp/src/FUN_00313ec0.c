extern int FUN_002cb4b0(void *);
extern void FUN_00313a08(void *);
struct S { char pad0[1176]; int a; };
void FUN_00313ec0(struct S *o) { if (FUN_002cb4b0(o)) { o->a = 0; FUN_00313a08(o); } }
