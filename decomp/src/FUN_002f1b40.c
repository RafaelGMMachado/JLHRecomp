extern void FUN_002ca978(void *, int); struct S { char pad0[0x48C]; int a; int b; char pad1[0x2C]; int c; }; void FUN_002f1b40(struct S *o) { o->c = 0; FUN_002ca978(o, 3); o->a = 7; o->b = 0x1E; }
