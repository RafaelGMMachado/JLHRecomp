/* Returns &table[i] for a table of words. */
struct Obj { int *p; };

int *FUN_00384e98(struct Obj *o, int i)
{
    return o->p + i;
}
