struct O { int x0; void *x4; };
extern int FUN_00325d18(void *);

int FUN_0019e000(struct O *o)
{
    return FUN_00325d18(o->x4) == 0;
}
