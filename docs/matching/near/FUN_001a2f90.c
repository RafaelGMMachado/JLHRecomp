asm(".extern D_003F7F84, 4");
extern float D_003A5CD0[];
extern int D_003F7F84;
extern void FUN_001a0e20(int, void *, int);
struct S { int c; int x; int y; int z; };

void FUN_001a2f90(void)
{
    struct S s;
    float x, y, z;

    x = D_003A5CD0[0] * 256.0f;
    y = D_003A5CD0[1] * 256.0f;
    z = D_003A5CD0[2] * 256.0f;
    s.x = (int)x;
    s.c = D_003F7F84;
    s.y = (int)y;
    s.z = (int)z;
    FUN_001a0e20(0x80, &s, 0x10);
}
