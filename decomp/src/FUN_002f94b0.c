extern int FUN_00374f74(int, char *);
extern char D_003F9C48[];
struct S { char pad0[180]; int a; };
struct T { char pad[0x2C]; int f; };
int FUN_002f94b0(struct S *o, struct T *t) { if (o->a) return 1; return FUN_00374f74(t->f, D_003F9C48) == 0; }
