extern long FUN_0017d9b0(int, int);
struct S { char pad0[8]; long a; int b; };
void FUN_002bf440(struct S *o, int p) { o->b = p; if (p) o->a = FUN_0017d9b0(p, 0); else o->a = 0; }
