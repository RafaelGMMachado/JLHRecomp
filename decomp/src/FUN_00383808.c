struct O { char p[8]; char *f8; };
extern char D_003B57D8[];
extern void FUN_0019d090(struct O *);

void FUN_00383808(struct O *o)
{
    o->f8 = D_003B57D8;
    FUN_0019d090(o);
}
