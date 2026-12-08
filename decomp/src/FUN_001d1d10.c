typedef struct { char pad[0xAC]; char state; } Inner;
typedef struct { Inner *p; } Obj;
extern char D_003D7D58[];
extern void FUN_00380ec0(int, char *);
extern void FUN_001d2270(Obj *);

void FUN_001d1d10(Obj *o)
{
    FUN_00380ec0(0x40000, D_003D7D58);
    o->p->state = 4;
    FUN_001d2270(o);
}
