struct O { char p[0x30]; void *f30; };
extern void FUN_00335160(void *);

void FUN_0033d008(struct O *o)
{
    if (o->f30)
        FUN_00335160(o->f30);
}
