struct Item { char p00[0x0C]; float f0C; float f10; char p14[0x30]; float f44; float f48; char p4C[0x20]; void *p6C; char p70[0x0C]; unsigned char b7C; char p7D[0x3B]; };
extern int D_003F85F8;
extern struct Item D_006C2D60[];
struct Args { int a0; int a1; };
int func_00101540(void *state, struct Args *args)
{
    int i = args->a1 - 1;
    int r = -1;
    if (i >= 0 && i < D_003F85F8) {
        r = (int)D_006C2D60[i].f10;
    }
    return r;
}
