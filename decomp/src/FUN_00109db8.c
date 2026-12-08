struct Obj { char pad[0x66]; short h; };

void FUN_00109db8(struct Obj *o, short v)
{
    o->h = v;
}
