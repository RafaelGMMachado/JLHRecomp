/* Hypothesis: reset of a small record (-1 ids, flags, zero fields). The
   `do { ... } while (0)` with a temp for the second -1 is a permuter find: it
   changes the constant's register allocation and the store scheduling. */
struct Rec { char pad[0x10]; int x10; int x14; char pad1[4]; short x1c; char x1e; char pad2; int x20; int x24; int x28; int x2c; char pad3[4]; int x34; };

void FUN_001929a8(struct Rec *o)
{
    int new_var;
    o->x14 = -1;
    o->x1e = 2;
    o->x1c = 0;
    o->x28 = 0;
    o->x24 = 0;
    o->x2c = 0;
    o->x34 = 0;
    do { new_var = -1; o->x10 = new_var; } while (0);
    o->x20 = 0;
}
