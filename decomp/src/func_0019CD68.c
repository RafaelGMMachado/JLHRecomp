struct O { char pad[0x30]; int x30; char pad1[0xa4]; int xd8; };

int func_0019CD68(struct O *o)
{
    int r = 0;
    if (o->x30 & 0x8000)
        r = o->xd8 == 0;
    return r;
}
