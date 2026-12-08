struct O { char pad[8]; int w8; int wc; int w10; int w14; char pad2[0x70]; char b88; };
void FUN_002b6a98(struct O *o)
{
    o->wc = -1;
    o->w8 = -1;
    o->w14 = -1;
    o->w10 = -1;
    o->b88 = 0;
}
