extern void FUN_002bf4b0(void *, int);
struct O { char pad[0x5c]; int w5c; };
void FUN_002b4330(struct O *o)
{
    if (++o->w5c == 3) o->w5c = 0;
    FUN_002bf4b0((char *)o + 0x278, 1 << o->w5c);
}
