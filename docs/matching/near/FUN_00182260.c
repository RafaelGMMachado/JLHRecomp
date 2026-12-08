struct E { short delta; short pad; void (*fn)(void *, int); };
struct O { struct E *vt; };
extern struct O D_006C7400;
void FUN_00182260(struct O *o) { struct O *p = o; if (p != &D_006C7400 && p != 0) p->vt[21].fn((char *)p + p->vt[21].delta, 3); }
