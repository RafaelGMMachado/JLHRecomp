struct Item { char p00[0x6C]; void *p6C; char p70[0x48]; };
extern int D_003F85F8;
extern struct Item D_006C2D60[];
struct Args { int a0; int a1; };
extern int FUN_00188fc8(void *);
int FUN_00102bb0(void *state, struct Args *args)
{
    int i = args->a1;
    if (i < D_003F85F8) { void *p = D_006C2D60[i].p6C; if (!p) return 0; FUN_00188fc8(p); } return 0;
}
