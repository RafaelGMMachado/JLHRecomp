extern void FUN_002fe048(void);
struct C { char pad[0x58]; char f; };
struct S { struct C *c; int pad; int a; };
void FUN_002fe008(struct S *o, int v) { if (o->a != v) { o->a = v; if (o->c->f == 3) FUN_002fe048(); } }
