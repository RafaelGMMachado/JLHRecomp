struct Obj { char pad[0x88]; char b88; };

int func_00111AC0(struct Obj *o, char *buf)
{
    char *start = buf;
    *buf++ = o->b88;
    return buf - start;
}
