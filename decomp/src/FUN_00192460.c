struct M { char pad[0x28]; int x; int y; int w; };
struct V { float x, y; };
extern struct M *D_003F7368;

struct V *FUN_00192460(struct V *o, int x, int y)
{
    struct V v;
    int ox = D_003F7368->x;
    int oy = D_003F7368->y;
    v.x = (float)((x + ox) * 24);
    v.y = (float)((y + oy) * 24);
    *o = v;
    return o;
}
