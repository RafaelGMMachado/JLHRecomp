/* Calls FUN_0017ce48 on the address of a sub-object and on three pointer fields. */
struct O { char p0[0x2c]; char *a; char p1[0x38]; char *b; char p2[0x38]; char *c; };
extern void FUN_0017ce48(char *);

void FUN_001aa260(struct O *o)
{
    FUN_0017ce48((char *)o + 0xB8);
    FUN_0017ce48(o->a);
    FUN_0017ce48(o->b);
    FUN_0017ce48(o->c);
}
