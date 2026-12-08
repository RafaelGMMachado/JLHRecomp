struct Rec { int a0; int a4; char s8[0x4c]; char s54[4]; };
extern int D_003F736C;
extern char D_003C8988[];
extern void FUN_00380ec0(int, char *, int, char *, char *, int);

int FUN_001044b0(void *ctx, struct Rec *r)
{
    FUN_00380ec0(4, D_003C8988, D_003F736C, r->s8, r->s54, r->a0);
    return 1;
}
