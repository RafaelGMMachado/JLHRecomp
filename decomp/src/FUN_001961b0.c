struct E { int a[6]; };
struct O { char pad[0xf0]; int f0; int f4; int f8; };

struct E *FUN_001961b0(struct O *o)
{
    if (o->f8 > 0)
        return (struct E *)o + o->f0;
    return 0;
}
