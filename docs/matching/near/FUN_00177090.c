extern int D_003F7B20;
extern int FUN_00176f38(int, int, int);
asm(".extern D_003F7B20, 4");

struct cache { int stamp, a, b, result; };

int FUN_00177090(struct cache *c)
{
    int t;

    if (c->stamp != D_003F7B20) {
        t = FUN_00176f38(c->a, c->b, 1);
        c->result = t;
        t = D_003F7B20;
        c->stamp = t;
    }
    return c->result;
}
