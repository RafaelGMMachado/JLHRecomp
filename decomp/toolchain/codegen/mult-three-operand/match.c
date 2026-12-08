/* Indexing 0x30-byte elements: cc1 keeps the multiply as the R5900
   three-operand `mult rd,rs,rt` (no shift/add decomposition). */
struct Item { char data[0x30]; };
struct Obj { char pad[0x62]; unsigned short base; };

struct Item *FUN_0017d7f0(struct Obj *o, int i)
{
    if (o->base == 0)
        return 0;
    return (struct Item *)((char *)o + o->base * 16) + i;
}
