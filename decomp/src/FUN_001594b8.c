/* Decrements a counter and fires when it reaches zero. */
struct Obj { char pad[0x58]; int n; };
extern void FUN_00182110(struct Obj *);

void FUN_001594b8(struct Obj *o)
{
    if (--o->n <= 0)
        FUN_00182110(o);
}
