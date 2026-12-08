struct O { char p[0x30]; void *f30; };
extern void FUN_003285b0(void *);

void FUN_0033d138(struct O *o)
{
    if (o->f30)
        FUN_003285b0(o->f30);
}
