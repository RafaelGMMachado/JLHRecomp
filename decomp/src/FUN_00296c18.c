struct Obj { char pad[0x312]; short s312; };

int FUN_00296c18(struct Obj *o)
{
    if (o->s312 < 0)
        return 1;
    return 0;
}