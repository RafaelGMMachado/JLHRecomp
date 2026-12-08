extern int D_003F7850;
asm(".extern D_003F7850, 4");
extern void *D_00575530[];
extern void FUN_00167690(void *, int);

void FUN_00166640(void)
{
    int i = 0;
    if (D_003F7850 > 0) {
again:
        do { } while (0);
        if (D_00575530[i])
            FUN_00167690(D_00575530[i], 3);
        i++;
        if (i < D_003F7850)
            goto again;
    }
    D_003F7850 = 0;
}
