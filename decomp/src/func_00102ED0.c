struct Item { char p00[0x0C]; float f0C; float f10; char p14[0x30]; float f44; float f48; char p4C[0x20]; void *p6C; char p70[0x0C]; unsigned char b7C; char p7D[0x3B]; };
extern int D_003F85F8;
extern struct Item D_006C2D60[];
int func_00102ED0(void)
{
    int n = D_003F85F8;
    int i = 0;
    if (n > 0) {
    again:
        D_006C2D60[i].f0C = D_006C2D60[i].f10;
        i++;
        if (i < n) goto again;
    }
    return 0;
}
