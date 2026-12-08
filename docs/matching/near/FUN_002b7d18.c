struct O { char pad[0x10]; unsigned char b10; };
int FUN_002b7d18(struct O *o)
{
    int r;
    unsigned char b = o->b10;
    if (!(b & 1)) r = b & 0xF9; else r = o->b10;
    return r;
}
