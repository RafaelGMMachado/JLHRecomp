struct O { int *p; };
extern void FUN_001c5430(int *, int);

void FUN_001dc640(struct O *o)
{
    FUN_001c5430(o->p, 1);
}
