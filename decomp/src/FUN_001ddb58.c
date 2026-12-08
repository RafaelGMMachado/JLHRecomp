struct O { int *p; };
extern void FUN_001c5478(int *, int, int, int);

void FUN_001ddb58(struct O *o, int x)
{
    FUN_001c5478(o->p, 5, x, 0);
}
