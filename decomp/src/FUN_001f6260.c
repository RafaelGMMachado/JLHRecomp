extern char D_003DA4E0[];
extern int FUN_00345a88(void);
extern void FUN_00380ec0(int, char *, int);
typedef struct { char pad[0x10]; float x10; } Obj;

int FUN_001f6260(Obj *o, float f)
{
    o->x10 = f;
    if (f < 0.0f) {
        o->x10 = 0.0f;
        FUN_00380ec0(0x1000, D_003DA4E0, FUN_00345a88());
    }
    return 1;
}
