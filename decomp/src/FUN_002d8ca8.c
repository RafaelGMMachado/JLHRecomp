struct C { char pad0[0x164]; float f164; char pad1[8]; int f170; };
struct S { char pad0[396]; int a; int b; char pad1[4]; struct C * c; };
void FUN_002d8ca8(struct S *o, int v) { o->a = v; if (v == 2) { if (o->b != 0 && o->c != 0) { o->c->f170 = 0; o->c->f164 = 1.0f; } } }
