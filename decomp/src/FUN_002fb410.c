extern void FUN_002ba7d8(char *, int);
struct S { char pad0[1280]; int a; };
void FUN_002fb410(struct S *o, int v) { FUN_002ba7d8((char *)o + 0x4B8, 0); o->a = v; }
