extern void FUN_002cdbd0(void *, int);
struct S { char pad0[1284]; int a; int b; char pad1[8]; int c; char pad2[208]; int d; };
void FUN_002d1c68(struct S *o) { if (o->d < 6) { o->b = o->a; o->a = 9; o->c = 0; FUN_002cdbd0(o, 3); } }
