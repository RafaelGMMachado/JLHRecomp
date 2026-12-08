struct Obj { char pad[0x5c]; int w5c; };
int func_002A7D90(struct Obj *o, int *buf)
{
    int *start = buf;
    *buf++ = o->w5c;
    return (char *)buf - (char *)start;
}
