struct G { char pad[0x44]; float f44; float f48; char pad2[0xb0]; float ffc; float f100; };
extern struct G D_006C2D60;

void FUN_00110d30(unsigned char *p, int on)
{
    if (on) {
        *p |= 4;
        D_006C2D60.f44 = D_006C2D60.f48;
        D_006C2D60.ffc = D_006C2D60.f100;
    } else
        *p &= ~4;
}
