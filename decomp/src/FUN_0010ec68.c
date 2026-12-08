struct Obj { char pad[0x34]; int x34; };

int FUN_0010ec68(struct Obj *o)
{
    return o->x34 >= 7 && o->x34 <= 10;
}
