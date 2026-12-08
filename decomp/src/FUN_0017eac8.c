asm(".extern D_003F7D48, 4");
struct Ent { long a; int b; void *o; };
struct Obj { char pad[0x60]; unsigned short f60; };
extern int D_003F7D48;
extern struct Ent D_005CE748[];

void FUN_0017eac8(struct Obj *o, int b, long a)
{
    if (o->f60) {
        int i = D_003F7D48;
        D_003F7D48 = i + 1;
        D_005CE748[i].o = o;
        D_005CE748[i].b = b;
        D_005CE748[i].a = a;
    }
}
