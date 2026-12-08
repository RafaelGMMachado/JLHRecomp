struct O { char pad[0x1c]; unsigned short s1c; };
void func_002BAA40(struct O *o, unsigned short m)
{
    if (m & 2) m &= 0xFFF6;
    if (m & 1) m &= 0xFFF5;
    if (m & 8) m &= 0xFFFC;
    o->s1c = m;
}
