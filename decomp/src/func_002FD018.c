struct C { char pad[0x27C]; int f; };
struct S { struct C * c; char pad0[20]; int a; char pad1[108]; int b; };
void func_002FD018(struct S *o) { if (o->a) o->c->f = 0; o->b = 0; }
