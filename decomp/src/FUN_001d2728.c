typedef struct { char pad[0x21C]; short x21C; char pad2[0x14A]; int index; } Inner;
typedef struct { Inner *p; } Obj;
extern char D_003D7E60[];
extern int D_003F736C;
extern int FUN_001ccca8(int);
extern void FUN_00380ec0(int, char *, int, int);

int FUN_001d2728(Obj *o)
{
    if (o->p->x21C > 0) {
        if (FUN_001ccca8(o->p->index) == 0)
            FUN_00380ec0(0x40, D_003D7E60, D_003F736C, o->p->index);
        return 0;
    }
    return 1;
}
