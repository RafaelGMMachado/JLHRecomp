struct O { char p[8]; char *f8; };
extern char D_003B57F0[];
extern void FUN_0019d090(struct O *);

void FUN_003837e0(struct O *o)
{
    o->f8 = D_003B57F0;
    FUN_0019d090(o);
}
