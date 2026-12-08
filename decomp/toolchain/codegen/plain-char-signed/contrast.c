/* Contrast: unsigned char loads with lbu. */
struct Obj { char pad[0xf1]; unsigned char f1; };

int FUN_0010a650(struct Obj *o)
{
    return o->f1;
}
