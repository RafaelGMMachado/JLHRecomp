extern void FUN_001a5b60(char *, void *);
struct S { char pad0[368]; int a; };
void FUN_0030c530(struct S *o) { if (o->a < 0) { o->a = 0x96; FUN_001a5b60((char *)o + 0x12C, o); } }
