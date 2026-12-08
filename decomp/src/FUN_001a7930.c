extern void FUN_00380ec0(int, char *, int, void *, int, int, int);
extern char D_003D3CE8[];
extern char D_003D3D10[];
extern int D_003F736C;
struct O { int a; int b; };

int FUN_001a7930(struct O *o, int x)
{
    if (o->b) {
        int v = o->a;
        FUN_00380ec0(0x20, D_003D3CE8, D_003F736C, o, x, v, v);
    } else {
        int v = o->a;
        FUN_00380ec0(0x20, D_003D3D10, D_003F736C, o, x, v, v);
    }
    return 1;
}
