struct S { char pad0[300]; float a; int b; int c; };
void FUN_00317c10(struct S *o) { if (o->b >= (int)(o->a * 60.0f)) { o->b = 0; o->c = 2; } }
