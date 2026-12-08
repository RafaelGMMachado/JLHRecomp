struct S { char pad0[0x59]; char c; char pad1[0x4A6]; int a; };
void FUN_002fb450(struct S *o) { char t = o->a; o->a = -1; o->c = t; }
