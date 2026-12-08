/* Increments a counter by 2 while it is below 0x3F3. */
struct Obj { char pad[0x16]; short n; };

int FUN_0014b6e0(struct Obj *o)
{
    if (o && o->n < 0x3F3) {
        o->n += 2;
        return 1;
    }
    return 0;
}
