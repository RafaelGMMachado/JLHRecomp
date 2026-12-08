extern char D_00561780[];
extern void FUN_00174f80(char *);
extern void FUN_001a5a30(int);
extern void FUN_001a5a10(int);

void FUN_00148d78(int on)
{
    FUN_00174f80(on ? D_00561780 : 0);
    FUN_001a5a30(on ^ 1);
    if (!on)
        FUN_001a5a10(0);
}
