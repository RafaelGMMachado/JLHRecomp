/* Field 4 of element i, or 0 when out of range. */
struct O { int a; unsigned int n; };
extern struct O *FUN_00386628(struct O *, unsigned int);

int FUN_001712a8(struct O *o, unsigned int i)
{
    if (i < o->n)
        return FUN_00386628(o, i)->n;
    return 0;
}
