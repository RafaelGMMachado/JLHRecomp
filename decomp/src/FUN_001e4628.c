typedef union { int w; unsigned short h; } U;
typedef struct { char pad[0x24]; U u; } O;

void FUN_001e4628(O *o)
{
    o->u.w = (o->u.w & ~0xF) | ((o->u.h & 0xF) | 1);
    o->u.w = (((o->u.w & ~0xF) | ((o->u.h & 0xF) | 8)) & ~0x70) | 0x40;
}
