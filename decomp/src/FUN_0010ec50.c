struct Obj { char pad[0x34]; int x34; };

int FUN_0010ec50(struct Obj *o)
{
    return !(o->x34 >= 1 && o->x34 <= 3);
}
