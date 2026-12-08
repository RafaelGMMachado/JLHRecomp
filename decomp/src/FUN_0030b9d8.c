struct S { char pad0[0x59]; char c; char pad1[0x280]; int a; };
void FUN_0030b9d8(struct S *o) { char t = o->a; o->a = -1; o->c = t; }
