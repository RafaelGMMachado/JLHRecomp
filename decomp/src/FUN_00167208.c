struct L { char p0[4]; int n; char p1[12]; int base; };
extern struct L *D_00575530[];

int FUN_00167208(int i, int k)
{
    struct L *l = D_00575530[i];
    return l->base + ((k % l->n) << 6);
}
