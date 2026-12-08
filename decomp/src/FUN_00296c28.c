/* Releases the member at +0x30C through FUN_00170c10 and clears the pointer. */
struct M { char pad[0x52C]; int x52c; };
struct Obj { char pad[0x30C]; struct M *m; };
extern int D_003F7AE0;
extern void FUN_00170c10(int, int);

void FUN_00296c28(struct Obj *o)
{
    if (o->m) {
        FUN_00170c10(D_003F7AE0, o->m->x52c);
        o->m = 0;
    }
}
