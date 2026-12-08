/* Contrast: spelling the multiply by 0x30 as shifts produces sll/addu
   instead of mult. */
struct Item { char data[0x30]; };
struct Obj { char pad[0x62]; unsigned short base; };

struct Item *FUN_0017d7f0(struct Obj *o, int i)
{
    if (o->base == 0)
        return 0;
    return (struct Item *)((char *)o + o->base * 16 + (i << 5) + (i << 4));
}
