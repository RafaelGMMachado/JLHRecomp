typedef struct { int x0; unsigned int x4; char pad[0x18]; float x20; } Obj;

int FUN_001f62b0(Obj *o, unsigned int c)
{
    o->x4 = c;
    o->x20 = (float)(unsigned int)((c >> 24) & 0xFF);
    return 1;
}
