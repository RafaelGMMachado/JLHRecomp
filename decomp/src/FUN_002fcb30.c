extern void FUN_003750c0(char *);
struct S { char pad0[8]; char c; };
void FUN_002fcb30(struct S *o, int v) { if (v) FUN_003750c0((char *)o + 8); else o->c = 0; }
