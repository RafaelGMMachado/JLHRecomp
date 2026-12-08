struct O { char b0; char pad[3]; int sub; void *p; int c; int n; int d; int e; };
extern void FUN_001929e0(void *);
extern void FUN_0025a200(void *, int);

void FUN_001938a0(struct O *o)
{
    FUN_001929e0(o->p);
    FUN_0025a200(&o->sub, 0);
    o->b0 = 0;
    o->d = -1;
    o->e = -1;
    o->n = 0;
    o->c = 0;
}
