struct O { char b0; char pad[3]; int sub; void *p; int c; int n; int d; int e; };
extern void FUN_0025a200(void *, int);
extern void *FUN_0017c778(int);
extern void *FUN_00192980(void *);

void FUN_001937d8(struct O *o)
{
    FUN_0025a200(&o->sub, 0);
    o->b0 = 0;
    o->c = 0;
    o->n = 0;
    o->d = -1;
    o->e = -1;
    o->p = FUN_00192980(FUN_0017c778(0x38));
}
