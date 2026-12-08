struct I { char pad[8]; int k; char pad2[0x14]; };
struct O { char pad[4]; char n; char pad1[3]; struct I it[1]; };

struct I *FUN_00106ee0(struct O *o, int k)
{
    int i;
    if (o == 0 || k == 0)
        return 0;
    i = 0;
    if (o->n > 0) {
        do {
            if (o->it[i].k == k)
                return &o->it[i];
            i++;
        } while (i < o->n);
    }
    return 0;
}
