struct S { char pad0[1172]; int a; char pad1[76]; int b; };
void FUN_002e7ba0(struct S *o) { if (o->a) { o->b += 2; if (o->b > 255) o->b = 255; } else { o->b -= 2; if (o->b < 0) o->b = 0; } }
