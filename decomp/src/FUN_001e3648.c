struct O { char p[0x180]; int v; };
extern void FUN_003750c0(char *);

void FUN_001e3648(struct O *o)
{
    o->v = 3;
    FUN_003750c0((char *)o + 0x184);
}
