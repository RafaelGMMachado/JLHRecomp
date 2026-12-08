extern int D_003F81D0;
asm(".extern D_003F81D0, 4");
extern void FUN_001aa2a0(void);

int FUN_0038c868(void)
{
    if (!D_003F81D0)
        FUN_001aa2a0();
    return D_003F81D0;
}
