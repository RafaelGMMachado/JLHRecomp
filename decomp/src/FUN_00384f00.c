/* Returns &table[i] for a table of words. */
struct Obj { int *p; };

int *FUN_00384f00(struct Obj *o, int i)
{
    return o->p + i;
}
