extern void FUN_0025a200(void *);
struct O { char pad[0x14]; int w14; char b18; };
void FUN_002ba7d8(struct O *o)
{
    FUN_0025a200((char *)o + 4);
    o->b18 = 0;
    o->w14 = 0;
}
