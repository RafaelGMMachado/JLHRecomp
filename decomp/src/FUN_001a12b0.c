asm(".extern D_003F7F80, 4");
asm(".extern D_003F7F88, 4");
extern float D_003F7F80;
extern float D_003F7F88;
extern char D_003D3118[];
extern void FUN_00380ec0(int, char *, int);
extern void FUN_001a2f00(int, float);
extern void FUN_001a1318(int, int, int);

void FUN_001a12b0(int a, int flags)
{
    FUN_00380ec0(8, D_003D3118, a);
    flags |= 2;
    FUN_001a2f00(2, D_003F7F88 * D_003F7F80);
    FUN_001a1318(2, a, flags | 0x20);
}
