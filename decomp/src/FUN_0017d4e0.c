struct Obj { char pad[0x48]; int f48; int f4C; int f50; };
extern void FUN_0017b458(int);

void FUN_0017d4e0(struct Obj *o)
{
    o->f50 = 0;
    FUN_0017b458(o->f4C);
    o->f48 = 0;
}
