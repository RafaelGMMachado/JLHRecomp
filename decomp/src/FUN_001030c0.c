struct S { char pad[0x7C]; unsigned char f; char pad2[0xB8 - 0x7D]; };
extern int D_003F85F8;
extern struct S D_006C2D60[];
extern int FUN_00181690(int, int, int);
extern void FUN_00179a10(int);

int FUN_001030c0(void)
{
    int i = 0;
    int n = D_003F85F8;
    if (n > 0) {
        do {
            if (((D_006C2D60 + i)->f & 0x1F) == 2)
                return 0;
            i++;
        } while (i < n);
    }
    FUN_00179a10(FUN_00181690(0, i, n));
    return 0;
}
