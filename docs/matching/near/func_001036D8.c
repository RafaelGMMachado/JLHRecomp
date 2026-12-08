struct S { char pad[0x6C]; int f; char pad2[0xB8 - 0x70]; };
extern int D_003F85F8;
extern struct S D_006C2D60[];

int func_001036D8(void)
{
    int i = 0;
    int n = D_003F85F8;
    if (n > 0) {
        do {
            if ((D_006C2D60 + i)->f != 0)
                return 1;
            i++;
        } while (i < n);
    }
    return 0;
}
