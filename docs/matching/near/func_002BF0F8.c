struct O { char pad[0x2d4]; signed char b2d4; };
char *func_002BF0F8(struct O *o)
{
    if (o->b2d4 == 2) return (char *)o + 0x274;
    return (char *)o + 0x214;
}
