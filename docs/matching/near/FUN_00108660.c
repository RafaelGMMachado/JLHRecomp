extern int FUN_00108750(int a, int b);
asm(".extern D_003F6DE8, 4");
extern int D_003F6DE8;

struct Entry { float key; short id; short pad; };
struct Tbl { char pad[0x14]; struct Entry e[4]; };

/* Hypothesis: finds or allocates a slot (key match) in a 4-entry table at o+0x14; returns (slot << 16) | handle. */
int FUN_00108660(struct Tbl *o, int a1, float key)
{
    int i;
    int r;
    for (i = 0; i < 4; i++) {
        short id = o->e[i].id;
        if (id != 0) {
            if (o->e[i].key == key) {
                r = FUN_00108750(a1, id);
                if (r) {
                    *(unsigned short *)&o->e[i].id |= r;
                    return (i << 16) | r;
                }
            }
        } else {
            r = FUN_00108750(a1, 0);
            o->e[i].key = key;
            *(unsigned short *)&o->e[i].id |= r;
            return (i << 16) | r;
        }
    }
    D_003F6DE8 = 1;
    return 0;
}
