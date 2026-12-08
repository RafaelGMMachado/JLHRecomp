/* Changes a mode when allowed.  The source order of the three stores is the
   one that reproduces the game's store order after scheduling. */
extern char D_003F72C4;
extern int D_003F72D0;
extern int D_003F728C;
extern int D_003F7334;
extern int D_003F7288;
asm(".extern D_003F72C4, 1");
asm(".extern D_003F72D0, 4");
asm(".extern D_003F728C, 4");
asm(".extern D_003F7334, 4");
asm(".extern D_003F7288, 4");

void FUN_00148108(int a)
{
    if (D_003F72C4 == 0 && D_003F72D0 >= 0x80 && D_003F728C != a) {
        D_003F7334 = a;
        D_003F728C = a;
        D_003F7288 = a ^ 1;
    }
}
